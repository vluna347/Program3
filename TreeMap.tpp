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

//Returns true if node exists & is red
template <std::totally_ordered K, class V>
bool TreeMap<K, V>::isRed(Node* node) const{
    return node != nullptr && node->color == Color::Red;
}

//Right-leaning red link gets fixed
template <std::totally_ordered K, class V>
typename TreeMap<K, V>::Node*
TreeMap<K, V>::rotateLeft(Node* h){
    Node* x = h->right;
    h->right = x->left;
    x->left = h;
    x->color = h->color;
    h->color = Color::Red;

    return x;
}

//Two consecutive reds on left fixed
template <std::totally_ordered K, class V>
typename TreeMap<K, V>::Node*
TreeMap<K, V>::rotateRight(Node* h){
    Node* x = h->left;
    h->left = x->right;
    x->right = h;
    x->color = h->color;
    h->color = Color::Red;
    return x;
}

//Node split, key pushed upwards
template <std::totally_ordered K, class V>
void TreeMap<K, V>::flipColors(Node* h){
    h->color = Color::Red;
    h->left->color = Color::Black;
    h->right->color = Color::Black;
}

//Recursive insertion helper
template <std::totally_ordered K, class V>
typename TreeMap<K, V>::Node*
TreeMap<K, V>::put(Node* h, const K& key, const V& value, bool& inserted){
if(h == nullptr){
    inserted = true;
    return new Node{
    key, value, Color::Red, nullptr, nullptr};
}
if(key < h->key){
    h->left = put(h->left, key, value, inserted);
}else if(key > h->key){
    h->right = put(h->right, key, value, inserted);
}else{
    h->value = value;
    inserted = false;
}
if(isRed(h->right) && !isRed(h->left))
    h = rotateLeft(h);
if(isRed(h->left) && isRed(h->left->left))
    h = rotateRight(h);
if(isRed(h->left) && isRed(h->right))
    flipColors(h);
return h;
}

//Deletes node in subtree
template <std::totally_ordered K, class V>
void TreeMap<K, V>::destroy(Node* node){
    if(node == nullptr)
    return;
    destroy(node->left);
    destroy(node->right);
    delete node;
}

//Helps heights
template <std::totally_ordered K, class V>
int TreeMap<K, V>::height(Node* node) const{
    if(node == nullptr)
        return -1;
    return 1 + std::max(height(node->left), height(node->right));
}

//In-order traversal helper
template <std::totally_ordered K, class V>
void TreeMap<K, V>::keys(Node* node, std::vector<K>& result) const{
if(node == nullptr)
    return;
keys(node->left, result);
result.push_back(node->key);
keys(node->right, result);
}

//Floor key helper
template <std::totally_ordered K, class V>
typename TreeMap<K, V>::Node*
TreeMap<K, V>::floorKey(Node* node, const K& key) const{
    if(node == nullptr)
        return nullptr;
    if(key == node->key)
        return node;
    if(key < node->key)
        return floorKey(node->left, key);
    Node* candidate = floorKey(node->right, key);

    if(candidate != nullptr)
        return candidate;

    return node;
}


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
