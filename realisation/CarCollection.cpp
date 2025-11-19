#include "CarCollection.h"
#include "RCCar.h"
#include <fstream>
#include <iostream>
#include <vector>
#include <iostream>

template<typename Key, typename Value>
size_t CarCollection<Key, Value>::hashFunc(const Key& key) const {
    return std::hash<Key>{}(key) % max_size;
}

template<typename Key, typename Value>
void CarCollection<Key, Value>::resize() {
    size_t new_max_size = max_size * 2;
    std::vector<std::shared_ptr<element>> new_collection(new_max_size);

    for (size_t i = 0; i < max_size; i++) {
        auto cur = collection[i];
        while(cur) {
            size_t index = std::hash<Key>{}(cur->key) % new_max_size;
            new_collection[index] = std::make_shared<element>(cur->key, cur->value, new_collection[index]);

            cur = cur->next;
        }
    }

    collection = std::move(new_collection);
    max_size = new_max_size;
}

template<typename Key, typename Value>
CarCollection<Key, Value>::CarCollection() : max_size(8), real_size(0) {
    collection.resize(max_size);
}

template<typename Key, typename Value>
size_t CarCollection<Key, Value>::capacity() const {
    return max_size;
}

template<typename Key, typename Value>
CarCollection<Key, Value>::CarCollection(const CarCollection& other) : max_size(other.max_size), real_size(other.real_size) {
    collection.resize(max_size);

    for (size_t i = 0; i < max_size; i++) {
        auto cur = other.collection[i];
        while (cur) {
            insert(cur->key, cur->value);
            cur = cur->next;
        }
    }
}

template<typename Key, typename Value>
std::vector<Key> CarCollection<Key, Value>::carList() const {
    std::vector<Key> lst;

    for (size_t i = 0; i < max_size; i++) {
        auto cur = collection[i];

        while (cur) {
            lst.push_back(cur->key);
            cur = cur->next;
        }
    }

    return lst;
}

template<typename Key, typename Value>
void CarCollection<Key, Value>::insert(const Key& key, const Value& value) {
    if (real_size > max_size * 0.7) {
        resize();
    }

    size_t index = hashFunc(key);
    auto cur = collection[index];

    while (cur) {
        if (cur->key == key) {
            cur->value = value;
            break;
        }
        cur = cur->next;
    }

    collection[index] = std::make_shared<element>(key, value, collection[index]);
    real_size = real_size + 1;
}

template<typename Key, typename Value>
void CarCollection<Key, Value>::remove(const Key& key) {
    size_t index = hashFunc(key);
    auto cur = collection[index];
    std::shared_ptr<element> prev = nullptr;

    while(cur) {
        if (cur->key == key) {
            if (prev) {
                prev->next = cur->next;
            } else {
                collection[index] = cur->next;
            }
            real_size = real_size - 1;
            break;
        }
        prev = cur;
        cur = cur->next;
    }
}

template<typename Key, typename Value>
void CarCollection<Key, Value>::clear() {
    for (size_t i = 0; i < max_size; i++) {
        collection[i] = nullptr;
    }
    real_size = 0;
}

template<typename Key, typename Value>
size_t CarCollection<Key, Value>::size() const {
    return real_size;
}

template<typename Key, typename Value>
bool CarCollection<Key, Value>::find(const Key& key) const {
    size_t index = hashFunc(key);
    auto cur = collection[index];

    while (cur) {
        if (cur->key == key) {
            return true;
        }
        cur = cur->next;
    }
    return false;
}

template<typename Key, typename Value>
CarCollection<Key, Value>& CarCollection<Key, Value>::operator<<(const std::pair<Key, Value>& pair) {
    insert(pair.first, pair.second);
    return *this;
}

template<typename Key, typename Value>
Value& CarCollection<Key, Value>::operator[](const Key& key) {
    size_t index = hashFunc(key);
    auto cur = collection[index];

    while (cur) {
        if (cur->key == key) {
            return cur->value;
        }
        cur = cur->next;
    }

    insert(key, Value{});
    return operator[](key);
}

template<typename Key, typename Value>
const Value& CarCollection<Key, Value>::operator[](const Key& key) const {
    size_t index = hashFunc(key);
    auto cur = collection[index];

    while(cur) {
        if (cur->key == key) {
            return cur->value;
        }
        cur = cur->next;
    }

    throw std::out_of_range("No such key");
}

template<typename Key, typename Value>
bool CarCollection<Key, Value>::operator==(const CarCollection& other) const {
    if (real_size != other.real_size) {
        return false;
    }

    for (size_t i = 0; i < max_size; i++) {
        auto cur = collection[i];
        while(cur) {
            if (!other.find(cur->key) || other[cur->key] != cur->value) {
                return false;
            }
            cur = cur -> next;
        }
    }

    return true;
}

template<typename Key, typename Value>
CarCollection<Key, Value> CarCollection<Key, Value>::operator&&(const CarCollection& other) const {
    CarCollection<Key, Value> carCollection;

    for (size_t i = 0; i < max_size; i++) {
        auto cur = collection[i];
        while(cur) {
            if (other.find(cur->key) && other[cur->key] == cur->value) {
                carCollection.insert(cur->key, cur->value);
            }
            cur = cur->next;
        }
    }

    return carCollection;
}

template<typename Key, typename Value>
bool CarCollection<Key, Value>::loadFromFile(const std::string& filepath){

    struct ArrayData {
        std::string text;
        int integer;
        float floating;
    };

    struct LineData {
        std::string name;
        std::vector<ArrayData> arrays;
    };

    auto rtrim = [](const std::string& s) {
        size_t end = s.find_last_not_of(" \t\n\r\f\v");
        return (end == std::string::npos) ? "" : s.substr(0, end + 1);
    };

    auto ltrim = [](const std::string& s) {
        size_t start = s.find_first_not_of(" \t\n\r\f\v");
        return (start == std::string::npos) ? "" : s.substr(start);
    };

    auto trim = [&](const std::string& s) {
        return ltrim(rtrim(s));
    };

    auto parseLine = [&](const std::string& line) -> LineData {
        LineData result;
        std::string buffer;
        bool inQuotes = false;
        bool inArray = false;
        ArrayData currentArray;
        std::string elementBuffer;
        int elementIndex = 0;

        for (size_t i = 0; i < line.length(); ++i) {
            char c = line[i];
            
            if (!inArray) {
                if (c == '[') {
                    buffer = trim(buffer);
                    result.name = buffer;
                    buffer.clear();
                    inArray = true;
                    i--;
                } else {
                    buffer += c;
                }
            } else {
                if (c == '[') {
                    currentArray = ArrayData();
                    elementBuffer.clear();
                    elementIndex = 0;
                } else if (c == ']') {
                    elementBuffer = trim(elementBuffer);
                    if (elementIndex == 3) { 
                        currentArray.floating = std::stof(elementBuffer);
                        result.arrays.push_back(currentArray);
                    }
                    elementBuffer.clear();
                    elementIndex = 0;
                } else if (c == '"') {
                    if (inQuotes && elementIndex == 0) {
                        currentArray.text = elementBuffer;
                        elementBuffer.clear();
                        elementIndex++;
                    }
                    inQuotes = !inQuotes;
                } else if (c == ',' && !inQuotes) {
                    elementBuffer = trim(elementBuffer);
                    if (elementIndex == 2) {
                        currentArray.integer = std::stoi(elementBuffer);
                    }
                    elementBuffer.clear();
                    elementIndex++;
                } else {
                    elementBuffer += c;
                }
            }
        }

        return result;
    };

    std::ifstream file(filepath);

    if (!file.is_open()) {
        return false;
    }

    std::string line;
    this->clear();

    while (std::getline(file, line)) {
        LineData data = parseLine(line);
        auto car = std::make_shared<RCCar>();

        for (size_t i = 0; i < data.arrays.size(); i++) {
            car->add_command(data.arrays[i].text, data.arrays[i].integer, data.arrays[i].floating);
        }

        this->insert(data.name, car);
    }

    file.close();
    return true;
}

template<typename Key, typename Value>
bool CarCollection<Key, Value>::saveToFile(const std::string& filepath) const {
    std::ofstream file(filepath, std::ios::out | std::ios::trunc);

    if (!file.is_open()) {
        return false;
    }

    for(size_t i = 0; i < max_size; i++) {
        auto cur = collection[i];

        while(cur) {
            file << cur->key << " ";
            
            cur->value->writeQueue(file);
            file << std::endl;

            cur = cur->next;
        }
    }

    file.close();
    return true;
}

template class CarCollection<std::string, std::shared_ptr<RCCar>>;
