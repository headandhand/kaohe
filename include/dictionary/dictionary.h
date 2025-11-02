#pragma once

#include <map>
#include <optional>
#include <string>
#include <vector>

namespace dictionary {

  /**
   * @brief A template dictionary class for storing key-value pairs
   * @tparam K Key type (must be comparable)
   * @tparam V Value type
   */
  template <typename K, typename V>
  class Dictionary {
    std::map<K, V> data;

  public:
    /**
     * @brief Default constructor
     */
    Dictionary() = default;

    /**
     * @brief Destructor
     */
    ~Dictionary() = default;

    /**
     * @brief Copy constructor
     */
    Dictionary(const Dictionary&) = default;

    /**
     * @brief Move constructor
     */
    Dictionary(Dictionary&&) noexcept = default;

    /**
     * @brief Copy assignment operator
     */
    Dictionary& operator=(const Dictionary&) = default;

    /**
     * @brief Move assignment operator
     */
    Dictionary& operator=(Dictionary&&) noexcept = default;

    /**
     * @brief Insert or update a key-value pair
     * @param key The key
     * @param value The value
     */
    void insert(const K& key, const V& value);

    /**
     * @brief Insert or update a key-value pair using move semantics
     * @param key The key
     * @param value The value (will be moved)
     */
    void insert(K&& key, V&& value);

    /**
     * @brief Get the value associated with a key
     * @param key The key to look up
     * @return Optional containing the value if found, empty optional otherwise
     */
    std::optional<V> get(const K& key) const;

    /**
     * @brief Check if a key exists in the dictionary
     * @param key The key to check
     * @return True if the key exists, false otherwise
     */
    bool contains(const K& key) const;

    /**
     * @brief Remove a key-value pair from the dictionary
     * @param key The key to remove
     * @return True if the key was removed, false if it didn't exist
     */
    bool remove(const K& key);

    /**
     * @brief Get the number of key-value pairs in the dictionary
     * @return The size of the dictionary
     */
    size_t size() const;

    /**
     * @brief Check if the dictionary is empty
     * @return True if empty, false otherwise
     */
    bool empty() const;

    /**
     * @brief Clear all key-value pairs from the dictionary
     */
    void clear();

    /**
     * @brief Get all keys in the dictionary
     * @return Vector containing all keys
     */
    std::vector<K> keys() const;

    /**
     * @brief Get all values in the dictionary
     * @return Vector containing all values
     */
    std::vector<V> values() const;

    /**
     * @brief Access value by key (creates entry if not exists)
     * @param key The key
     * @return Reference to the value
     */
    V& operator[](const K& key);

    /**
     * @brief Access value by key (const version)
     * @param key The key
     * @return Const reference to the value
     * @throws std::out_of_range if key doesn't exist
     */
    const V& operator[](const K& key) const;
  };

  // Implementation

  template <typename K, typename V>
  void Dictionary<K, V>::insert(const K& key, const V& value) {
    data[key] = value;
  }

  template <typename K, typename V>
  void Dictionary<K, V>::insert(K&& key, V&& value) {
    data[std::move(key)] = std::move(value);
  }

  template <typename K, typename V>
  std::optional<V> Dictionary<K, V>::get(const K& key) const {
    auto it = data.find(key);
    if (it != data.end()) {
      return it->second;
    }
    return std::nullopt;
  }

  template <typename K, typename V>
  bool Dictionary<K, V>::contains(const K& key) const {
    return data.find(key) != data.end();
  }

  template <typename K, typename V>
  bool Dictionary<K, V>::remove(const K& key) {
    return data.erase(key) > 0;
  }

  template <typename K, typename V>
  size_t Dictionary<K, V>::size() const {
    return data.size();
  }

  template <typename K, typename V>
  bool Dictionary<K, V>::empty() const {
    return data.empty();
  }

  template <typename K, typename V>
  void Dictionary<K, V>::clear() {
    data.clear();
  }

  template <typename K, typename V>
  std::vector<K> Dictionary<K, V>::keys() const {
    std::vector<K> result;
    result.reserve(data.size());
    for (const auto& pair : data) {
      result.push_back(pair.first);
    }
    return result;
  }

  template <typename K, typename V>
  std::vector<V> Dictionary<K, V>::values() const {
    std::vector<V> result;
    result.reserve(data.size());
    for (const auto& pair : data) {
      result.push_back(pair.second);
    }
    return result;
  }

  template <typename K, typename V>
  V& Dictionary<K, V>::operator[](const K& key) {
    return data[key];
  }

  template <typename K, typename V>
  const V& Dictionary<K, V>::operator[](const K& key) const {
    return data.at(key);
  }

}  // namespace dictionary
