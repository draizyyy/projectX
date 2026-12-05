#pragma once

template <typename T>
class IVisitor {
public:
    virtual ~IVisitor() = default;
    
    virtual void Visit(const T& value) = 0;
    
    virtual void OnStart() {}
    virtual void OnFinish() {}
};