#pragma once
#include <vector>
#include "observer.h"

class observable
{
protected:
    std::vector<observer*> subscribers;
public:
    virtual void subscribe(observer* subscriber);
    virtual void unsubscribe(observer* subscriber);
    virtual ~observable() = default;
};