#pragma once
#include <memory>
#include <string>
#include "../../lib/hashing_algorithms/hash.h"
#include "../../lib/hashing_algorithms/crc32.h"
#include "../../lib/hashing_algorithms/md5.h"
#include "../../lib/hashing_algorithms/sha1.h"
#include "../../lib/hashing_algorithms/sha256.h"
#include "../../lib/hashing_algorithms/sha3.h"

class hash_function_factory
{
public:
    static std::unique_ptr<Hash> create(std::string str);
    static std::string get_available();
};