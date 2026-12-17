#pragma once
#include <vector>
#include <functional>
#include <string>
#include <utility>

namespace campusroute::dsa {

template <typename Key, typename Value>
class HashTable {
    struct Entry { Key key; Value value; };
    std::vector<std::vector<Entry>> buckets_;
    std::size_t count_{0};
    std::size_t indexFor(const Key& key) const { return std::hash<Key>{}(key) % buckets_.size(); }
public:
    explicit HashTable(std::size_t bucketCount=31):buckets_(bucketCount ? bucketCount : 1){}
    void insertOrAssign(const Key& key,const Value& value) {
        auto& b=buckets_[indexFor(key)];
        for(auto& e:b) if(e.key==key){e.value=value;return;}
        b.push_back({key,value});++count_;
    }
    Value* find(const Key& key) {
        auto& b=buckets_[indexFor(key)]; for(auto& e:b) if(e.key==key)return &e.value; return nullptr;
    }
    const Value* find(const Key& key) const {
        const auto& b=buckets_[indexFor(key)]; for(const auto& e:b) if(e.key==key)return &e.value; return nullptr;
    }
    bool erase(const Key& key) {
        auto& b=buckets_[indexFor(key)];
        for(auto it=b.begin();it!=b.end();++it) if(it->key==key){b.erase(it);--count_;return true;}
        return false;
    }
    void clear() { for(auto& bucket:buckets_) bucket.clear(); count_=0; }
    std::size_t size()const noexcept{return count_;}
};

} // namespace campusroute::dsa
