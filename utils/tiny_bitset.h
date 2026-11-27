#pragma once
#include <memory>
#include <bitset>
#include <iostream>

std::bitset<8> s;

class tiny_bitset{
    // has no bounds checking but has a max size of 8
    uint8_t data;
    friend std::ostream& operator<<(std::ostream& os, const tiny_bitset tbs);
    public:
    tiny_bitset() : data(0) {};
    tiny_bitset(const tiny_bitset& other) : data(other.data) {};
    tiny_bitset(size_t x)  : data(x) {};
    tiny_bitset(int x)     : data(x) {};
    tiny_bitset(uint8_t x) : data(x) {};

    tiny_bitset& operator=(size_t x){
        data = static_cast<uint8_t>(x);
        return *this;
    }
    tiny_bitset& operator=(int x){
        data = static_cast<uint8_t>(x);
        return *this;
    }
    tiny_bitset& operator=(uint8_t x){
        data = x;
        return *this;
    }
    tiny_bitset& operator=(tiny_bitset x){
        data = x.data;
        return *this;
    }
    bool at(size_t b) const{
        return (this->data >> b) % 2 != 0;
    }
    void reset() {
        this->data = 0;
    }
    void flip(size_t b){
        // 0 ^ 1 = 1
        // 1 ^ 1 = 0
        this->data ^= (1 << b);
    }
    void set(size_t b){
        this->data |= (1 << b);
    }
    void reset(size_t b){
        this->data &= ~(1 << b);
    }
    bool all(size_t sz) const{
        int l = (1 << sz) - 1;
        return (this->data & l) == l;
    }
    bool all() const{
        return this->data == 0xFF;
    }
    bool any(size_t sz) const{
        return (this->data & ((1 << sz) - 1)) != 0;
    }
    bool any() const{
        return this->data != 0; 
    }
    bool none() const{
        return this->data == 0;
    }
    bool none(size_t sz) const{
        return (this->data & ((1 << sz) - 1)) == 0;
    }
    int getData() const{
        return this->data;
    }
}; 
std::ostream& operator<<(std::ostream& os, const tiny_bitset tbs){
    os << "{";
    for (int i = 0; i < 8; i++){
        if (tbs.at(i)) os << "1";
        else os << "0";
        if (i < 7) os << ", ";
        else os << "}";
    }
    return os;
} 