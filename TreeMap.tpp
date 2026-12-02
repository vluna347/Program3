// TreeMap.tpp -- implementation of TreeMap<K, V>. Included at the end of TreeMap.h.
//
// Name: Valerie Luna
// SDSU ID: 133407882
//
//
// (Self note- Finish code, then work on part C, then part D, other files and code defense)
// Every function below is a stub that compiles but does nothing useful.
// Replace each TODO with your implementation. Most of these are easiest to
// write with recursive private helpers that you declare in TreeMap.h.

#include <stdexcept>
#include <algorithm>

isRed();
rotateLeft();
rotateRight();
flipColors();
put(Node*);
destroy();
height(Node*);
keys(Node*);
floorKey(Node*);

//Frees all nodes
template <std::totally_ordered K, class V>
TreeMap<K, V>::~TreeMap() {
    destroy(root_);
}

//Insertes/replaces key-value pair
template <std::totally_ordered K, class V>
bool TreeMap<K, V>::put(const K& key, const V& value) {
    bool inserted = false;

    root_ = put(root_, key, value, inserted);

    if(root_ != nullptr)
        root_ ->color = Color::Black;
    if(inserted)
        ++size_;
    return inserted;
}

//Returns the values associated w/ key
template <std::totally_ordered K, class V>
std::optional<V> TreeMap<K, V>::get(const K& key) const {
    Node* current = root_;
    while(current != nullptr){
        if(key < current ->key){
            current = current->left;
        }
        else if(key > current->key){
            current = current->right;
        }else{
            return current->value;
        }
    }
    return std::nullopt;
}

//Returns true if key exists
template <std::totally_ordered K, class V>
bool TreeMap<K, V>::contains(const K& key) const {
    return get(key).has_value();
}

template <std::totally_ordered K, class V>
std::size_t TreeMap<K, V>::size() const {
    return size_;
}

template <std::totally_ordered K, class V>
bool TreeMap<K, V>::empty() const {
    return size_ == 0;
}

//Returns height of tree
template <std::totally_ordered K, class V>
int TreeMap<K, V>::height() const {
    return height(root_);
}

//Returns largest key </= to key
template <std::totally_ordered K, class V>
std::optional<K> TreeMap<K, V>::floorKey(const K& key) const {
Node* result= floorKey(root_, key);
    if(result == nullptr)
        return std::nullopt;
    return result->key;
}

//Keys returned in ascending order
template <std::totally_ordered K, class V>
std::vector<K> TreeMap<K, V>::keys() const {
    std::vector<K> result;
    keys(root_, result);
    return result;
}

template <std::totally_ordered K, class V>
bool TreeMap<K, V>::remove(const K& key) {
    // EXTRA CREDIT. Leave this stub unchanged if you do not attempt it.
    (void)key;
    throw std::logic_error("TreeMap::remove not implemented");
}
