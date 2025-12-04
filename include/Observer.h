#pragma once

#include <algorithm>
#include <vector>

class Observer {
public:
    virtual ~Observer() = default;
    virtual void notify() = 0;
};

class Observable {
public:
    void attach(Observer* o) {
        if (!o) return;
        if (std::find(observers_.begin(), observers_.end(), o) == observers_.end()) {
            observers_.push_back(o);
        }
    }

    void detach(Observer* o) {
        observers_.erase(std::remove(observers_.begin(), observers_.end(), o), observers_.end());
    }

protected:
    void notifyObservers() {
        for (auto* o : observers_) {
            if (o) o->notify();
        }
    }

private:
    std::vector<Observer*> observers_;
};
