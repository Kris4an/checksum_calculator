#include "observable.h"

void observable::subscribe(observer* subscriber)
{
    subscribers.push_back(subscriber);
}

void observable::unsubscribe(observer* subscriber)
{
    for(auto i = subscribers.begin(); i != subscribers.end(); i++)
    {
        if(*i == subscriber)
        {
            subscribers.erase(i);
            break;
        }
    }
}