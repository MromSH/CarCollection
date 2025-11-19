#ifndef LAB4
#define LAB4

#include <string>
#include <vector>
#include <memory>

template<typename Key, typename Value>
class CarCollection {

    private:
        struct element {
            std::shared_ptr<element> next;
            Key key;
            Value value;

            element(const Key& k, const Value& v, std::shared_ptr<element> n = nullptr):
                key(k), value(v), next(n) {}
        };

        size_t max_size;
        size_t real_size;

        std::vector<std::shared_ptr<element>> collection;

        size_t hashFunc(const Key& key) const;

        void resize();

    public:
        CarCollection();
        CarCollection(const CarCollection& other);

        ~CarCollection() = default;

        void insert(const Key& key, const Value& value);
        void remove(const Key& key);
        void clear();
        size_t size() const;
        size_t capacity() const;
        std::vector<Key> carList() const;
        bool find(const Key& key) const;

        CarCollection& operator<<(const std::pair<Key, Value>& pair);
        Value& operator[](const Key& key);
        const Value& operator[](const Key& key) const;
        bool operator==(const CarCollection& other) const;
        CarCollection operator&&(const CarCollection& other) const;

        bool loadFromFile(const std::string& filepath);
        bool saveToFile(const std::string& filename) const;
};

#endif
