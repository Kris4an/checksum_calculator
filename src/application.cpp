#include <filesystem>
#include <fstream>
#include <iostream>
#include <njson/json.hpp>
#include <sstream>
#include <tclap/CmdLine.h>
#include <thread>
#include <memory>
#include "calculators/general_checksum_calculator.h"
#include "calculators/hash_function_factory.h"
#include "file_system/link_file_builder.h"
#include "file_system/simple_file_builder.h"
#include "observers/progress_reporter.h"
#include "visitors/report_writer.h"
#include "visitors/stream_writer_factory.h"
#include "pauser.h"
#include "verifiers/text_verifier.h"
#include "verifiers/json_verifier.h"

int main(int argc, char *argv[])
{
	try
	{
		TCLAP::CmdLine cmd("Checksum calculator", ' ', "0.67");
		TCLAP::ValueArg<std::string> path_arg("p", "path", "path to the file/directory you want to proccess", false, "./", "path");
		TCLAP::ValueArg<std::string> target_arg("t", "target", "path to a file where the results will be saved", false, "", "path");
		TCLAP::ValueArg<std::string> algorithm_arg("a", "algorithm", "hashing algorithm to use", true, "MD5", hash_function_factory::get_available());
		TCLAP::ValueArg<std::string> format_arg("f", "format", "select output format", false, "text", stream_writer_factory::get_available());
		TCLAP::SwitchArg verify_switch("c", "checksum", "verify checksums against already calculated", false);
		TCLAP::SwitchArg symlink_switch("s", "symlinks", "follow symlinks", false);
		TCLAP::SwitchArg relative_paths_switch("r", "relative", "use relative paths", false);

		cmd.add(path_arg);
		cmd.add(target_arg);
		cmd.add(algorithm_arg);
		cmd.add(format_arg);
		cmd.add(verify_switch);
		cmd.add(symlink_switch);
		cmd.add(relative_paths_switch);

		cmd.parse(argc, argv);

		const std::string path_str = path_arg.getValue();
		const std::string target_str = target_arg.getValue();
		const std::string algorithm_str = algorithm_arg.getValue();
		const std::string format_str = format_arg.getValue();
		const bool verify_mode = verify_switch.getValue();
		const bool follow_symlink = symlink_switch.getValue();
		const bool canonize_paths = !relative_paths_switch.getValue();

		if (verify_mode)
		{
			std::unique_ptr<verifier> ver;

			if(format_str == "text") ver = make_unique<text_verifier>(std::make_unique<general_checksum_calculator>(hash_function_factory::create(algorithm_str)));
			else if(format_str == "json") ver = make_unique<json_verifier>(std::make_unique<general_checksum_calculator>(hash_function_factory::create(algorithm_str)));
			ver->verify(path_str);
		}
		else
		{
			std::stringstream out_stream;
			std::ofstream out_file;
			std::ostream* target = &out_stream;

			if (target_arg.isSet())
			{
				out_file.open(target_str);
				target = &out_file;
				if (!out_file.is_open())
				{
					std::cerr << "Could not open target file at path: " << target_str << '\n';
					return 0;
				}
			}

			std::unique_ptr<abstract_file_builder> file_builder;
			if (follow_symlink)
				file_builder = std::make_unique<link_file_builder>(canonize_paths);
			else
				file_builder = std::make_unique<simple_file_builder>(canonize_paths);

			std::filesystem::path dir_path(path_str);

			abstract_file *file_tree = file_builder->create(dir_path);


			if (!file_tree)
				throw std::invalid_argument("Invalid path: " + path_str);

			pauser stream_pauser;
			hash_stream_writer *stream_writer = stream_writer_factory::create(format_str, std::make_unique<general_checksum_calculator>(hash_function_factory::create(algorithm_str)), *target, &stream_pauser);

			progress_reporter p_reporter(std::cout);
			p_reporter.set_total(file_tree->size());

			stream_writer->subscribe(&p_reporter);

			//file_tree->attach_visitor(stream_writer);
			std::thread processing_thread(&abstract_file::attach_visitor, file_tree, stream_writer);

			std::thread input_check_thread(&pauser::check_for_pause, &stream_pauser);
			

			processing_thread.join();

			while(stream_pauser.is_paused())
			{
				input_check_thread.join();
				std::cout << "\nDo you want to continue? [y/N]\n";
				char answer;
				std::cin >> answer;
				if(answer=='y' || answer=='Y')
				{
					stream_writer->restore(stream_pauser.get_memento());
					stream_pauser.resume();

					std::thread processing_thread2(&abstract_file::attach_visitor, file_tree, stream_writer);
					std::thread new_input_check_thread(&pauser::check_for_pause, &stream_pauser);
					std::swap(input_check_thread, new_input_check_thread);
					processing_thread2.join();
				}
				else break;
			}

			stream_pauser.set_finished();

			if(input_check_thread.joinable()) input_check_thread.detach();

			if(!target_arg.isSet()) 
				std::cout << "\n" << out_stream.str();
			else 
			{
				out_file.close();
				std::cout << '\n';
			}

			delete file_tree;
			delete stream_writer;
			
			std::cout << "Press enter to exit\n";
		}
	}
	catch (const TCLAP::ArgException e)
	{
		std::cerr << "error: " << e.error() << " for arg " << e.argId() << std::endl;
	}
	catch (const nlohmann::json::exception e)
	{
		std::cerr << "Wrong json format" << std::endl;
	}
	catch (const std::exception& e)
	{
		std::cerr << "Something went wrong. " <<e.what() << std::endl;
		return 1;
	}
	return 0;
}