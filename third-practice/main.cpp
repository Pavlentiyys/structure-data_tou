#include <iostream>
#include <vector>
#include <list>
#include <string>
#include <functional>
#include <chrono>     

class HashMap {
private:
    struct Entry {
        std::string key;
        std::string value;
        Entry(const std::string& k, const std::string& v) : key(k), value(v) {}
    };

    size_t capacity = 16;
    std::vector<std::list<Entry>> buckets;
    size_t num_elements = 0;
    double load_factor_threshold = 0.75;

    size_t get_hash(const std::string& key) const {
        return std::hash<std::string>{}(key) % capacity;
    }

    void resize(size_t new_capacity) {
        std::vector<std::list<Entry>> new_buckets(new_capacity);
        for (auto& bucket : buckets) {
            for (auto& entry : bucket) {
                size_t new_hash = std::hash<std::string>{}(entry.key) % new_capacity;
                new_buckets[new_hash].push_back(entry);
            }
        }
        buckets = std::move(new_buckets);
        capacity = new_capacity;
    }

public:
    HashMap() : buckets(capacity) {}

    void put(const std::string& key, const std::string& value) {
        size_t hash = get_hash(key);
        auto& bucket = buckets[hash];
        for (auto& entry : bucket) {
            if (entry.key == key) {
                entry.value = value;
                return;
            }
        }
        bucket.emplace_back(key, value);
        ++num_elements;
        if (static_cast<double>(num_elements) / capacity > load_factor_threshold) {
            resize(capacity * 2);
        }
    }

    std::string get(const std::string& key) const {
        size_t hash = get_hash(key);
        const auto& bucket = buckets[hash];
        for (const auto& entry : bucket) {
            if (entry.key == key) {
                return entry.value;
            }
        }
        return ""; // Не найдено
    }

    bool remove(const std::string& key) {
        size_t hash = get_hash(key);
        auto& bucket = buckets[hash];
        for (auto it = bucket.begin(); it != bucket.end(); ++it) {
            if (it->key == key) {
                bucket.erase(it);
                --num_elements;
                return true;
            }
        }
        return false;
    }

    void print() const {
        for (size_t i = 0; i < capacity; ++i) {
            std::cout << "Bucket " << i << ": ";
            for (const auto& entry : buckets[i]) {
                std::cout << "(" << entry.key << ", " << entry.value << ") ";
            }
            std::cout << std::endl;
        }
    }
};

class LinearMap {
private:
    std::vector<std::pair<std::string, std::string>> data;

public:
    void put(const std::string& key, const std::string& value) {
        for (auto& p : data) {
            if (p.first == key) {
                p.second = value;
                return;
            }
        }
        data.emplace_back(key, value);
    }

    std::string get(const std::string& key) const {
        for (const auto& p : data) {
            if (p.first == key) {
                return p.second;
            }
        }
        return "";
    }

    bool remove(const std::string& key) {
        for (auto it = data.begin(); it != data.end(); ++it) {
            if (it->first == key) {
                data.erase(it);
                return true;
            }
        }
        return false;
    }
};

void test_efficiency() {
    HashMap hmap;
    LinearMap lmap;
    const int N = 10000; // Количество элементов для теста

    // Тест вставки в HashMap
    auto start = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < N; ++i) {
        std::string key = "key" + std::to_string(i);
        hmap.put(key, "value" + std::to_string(i));
    }
    auto end = std::chrono::high_resolution_clock::now();
    std::cout << "HashMap insert time: " << std::chrono::duration<double>(end - start).count() << " s" << std::endl;

    // Тест вставки в LinearMap
    start = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < N; ++i) {
        std::string key = "key" + std::to_string(i);
        lmap.put(key, "value" + std::to_string(i));
    }
    end = std::chrono::high_resolution_clock::now();
    std::cout << "LinearMap insert time: " << std::chrono::duration<double>(end - start).count() << " s" << std::endl;

    // Тест поиска в HashMap
    start = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < N; ++i) {
        std::string key = "key" + std::to_string(i);
        hmap.get(key);
    }
    end = std::chrono::high_resolution_clock::now();
    std::cout << "HashMap search time: " << std::chrono::duration<double>(end - start).count() << " s" << std::endl;

    // Тест поиска в LinearMap
    start = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < N; ++i) {
        std::string key = "key" + std::to_string(i);
        lmap.get(key);
    }
    end = std::chrono::high_resolution_clock::now();
    std::cout << "LinearMap search time: " << std::chrono::duration<double>(end - start).count() << " s" << std::endl;
}

int main() {
    HashMap map;
    int choice;
    do {
        std::cout << "\nМеню:\n";
        std::cout << "1. Добавить лицензию\n";
        std::cout << "2. Найти лицензию\n";
        std::cout << "3. Удалить лицензию\n";
        std::cout << "4. Вывести таблицу\n";
        std::cout << "5. Тест эффективности\n";
        std::cout << "6. Выход\n";
        std::cout << "Выбор: ";
        std::cin >> choice;
        std::cin.ignore(); // Для очистки буфера после cin

        if (choice == 1) {
            std::string key, value;
            std::cout << "Ключ (серийный номер): ";
            std::getline(std::cin, key);
            std::cout << "Значение (описание софта): ";
            std::getline(std::cin, value);
            map.put(key, value);
            std::cout << "Лицензия добавлена/обновлена.\n";
        } else if (choice == 2) {
            std::string key;
            std::cout << "Ключ (серийный номер): ";
            std::getline(std::cin, key);
            std::string val = map.get(key);
            if (val.empty()) {
                std::cout << "Лицензия не найдена.\n";
            } else {
                std::cout << "Описание: " << val << "\n";
            }
        } else if (choice == 3) {
            std::string key;
            std::cout << "Ключ (серийный номер): ";
            std::getline(std::cin, key);
            if (map.remove(key)) {
                std::cout << "Лицензия удалена.\n";
            } else {
                std::cout << "Лицензия не найдена.\n";
            }
        } else if (choice == 4) {
            std::cout << "Содержимое HashMap:\n";
            map.print();
        } else if (choice == 5) {
            std::cout << "Тестирование эффективности...\n";
            test_efficiency();
        }
    } while (choice != 6);

    return 0;
}