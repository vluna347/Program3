// HashMap.tpp -- implementation of HashMap<V>. Included at the end of HashMap.h.
//
// Name: Valerie Luna
// SDSU ID: 133407882
//(Self note- Finish code, then work on part C, then part D, other files and code defense)
// Every function below is a stub that compiles but does nothing useful.
// Replace each TODO with your implementation.

template <class V>
HashMap<V>::HashMap() : HashMap(DEFAULT_BUCKETS) {}

//Empty hash table created
template <class V>
HashMap<V>::HashMap(std::size_t initialBuckets) {
    buckets_ = std::vector<Node*>(initialBuckets, nullptr);
    size_ = 0;
}

//Frees the nodes in the bucket
template <class V>
HashMap<V>::~HashMap() {
    for(Node* head : buckets_){
        while(head != nullptr){
            Node* temp = head;
            head = head->next;
            delete temp;
        }
     }
}

//Key-value pair inserted/replaces existing value
template <class V>
bool HashMap<V>::put(const std::string& key, const V& value) {
    std::size_t index = hashString(key) % buckets_.size();
    Node* current = buckets_[index];
    while(current != nullptr){
        if(current->key == key){
            current->value = value;
            return false;
        }
        current = current->next;
}
//Load factor kept at 2.0 or <
if((size_ + 1.0) / buckets_.size() > 2.0){
    rehash(buckets_.size() * 2);
}
index = hashString(key) % buckets_.size();
Node* newNode = new Node{key, value, buckets_[index]};
buckets_[index] = newNode;
++size_;
return true;
}

//Returns associated key values
template <class V>
std::optional<V> HashMap<V>::get(const std::string& key) const {
    std::size_t index = hashString(key) % buckets_.size();
    Node* current = buckets_[index];
    while(current != nullptr){
        if(current->key == key)
            return current->value;
        current = current->next;
    }
return std::nullopt;
}

//Returns true if key exists
template <class V>
bool HashMap<V>::contains(const std::string& key) const {
    return get(key).has_value();
}

//Key-value pairs removed
template <class V>
bool HashMap<V>::remove(const std::string& key) {
    std::size_t index = hashString(key) % buckets_.size();
Node* current = buckets_[index];
Node* previous = nullptr;

while(current != nullptr){
    if(current->key == key){
        if(previous == nullptr){
            buckets_[index] = current->next;
        }else{
            previous->next = current->next;
        }
            delete current;
            --size_;
            return true;
            }
        previous = current;
        current = current->next;
    }
    return false;
}

template <class V>
std::size_t HashMap<V>::size() const{
    return size_;
}

template <class V>
bool Hashmap<V>::empty() const{
    return size_ == 0;
}

template <class V>
std::size_t HashMap<V>::bucketCount() const{
    return buckets_.size();
}

//Current load factor returned
template <class V>
double HashMap<V>::loadFactor() const {
    return static_cast<double>(size_)/ buckets_.size();
}

//Finds longest linked-list chain
template <class V>
std::size_t HashMap<V>::longestChain() const {
    std::size_t longest = 0;
    for(Node* head : buckets_){
        std::size_t length = 0;
        Node* current = head;
        while(current != nullptr){
            ++length;
            current = current->next;
        }
        if(length > longest)
            longest = length;
        }
        return longest;
}

template <class V>
std::size_t HashMap<V>::hashString(const std::string& s) {
    std::size_t hash = 0;
for(char c : s){
    hash = hash * 31 + static_cast<unsigned char>(c);
    }
    return hash; 
}

template <class V>
void HashMap<V>::rehash(std::size_t newBucketCount) {
    std::vector<Node*> newBuckets(
        newBucketCount, nullptr);
    for(Node* head : buckets_){
        while(head != nullptr){
            Node* next = head->next;
            std::size_t index = hashString(head->key) % newBucketCount;
            head->next = newBuckets[index];
            newBuckets[index] = head;
            head = next;
            }
        }
    buckets_ = std::move(newBuckets);
}
