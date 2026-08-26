#include <bits/stdc++.h>
using namespace std;

struct Item {
    int id;
    int priority;
    string value;
};

class PriorityQueue {
private:
    vector<Item> heap;
    int nextId = 1;
    string fileName = "data.txt";

    void heapifyUp(int i) {
        while (i > 0) {
            int parent = (i - 1) / 2;

            if (heap[parent].priority <= heap[i].priority)
                break;

            swap(heap[parent], heap[i]);
            i = parent;
        }
    }

    void heapifyDown(int i) {
        int n = heap.size();

        while (true) {
            int smallest = i;
            int left = 2 * i + 1;
            int right = 2 * i + 2;

            if (left < n &&
                heap[left].priority < heap[smallest].priority) {
                smallest = left;
            }

            if (right < n &&
                heap[right].priority < heap[smallest].priority) {
                smallest = right;
            }

            if (smallest == i)
                break;

            swap(heap[i], heap[smallest]);
            i = smallest;
        }
    }

    int findIndex(int id) {
        for (int i = 0; i < heap.size(); i++) {
            if (heap[i].id == id)
                return i;
        }

        return -1;
    }

    void save() {
        ofstream file(fileName);

        file << nextId << '\n';

        for (auto item : heap) {
            file << item.id << '\n';
            file << item.priority << '\n';
            file << item.value << '\n';
        }
    }

    void load() {
        ifstream file(fileName);

        if (!file)
            return;

        file >> nextId;
        file.ignore();

        while (true) {
            Item item;

            if (!(file >> item.id))
                break;

            file >> item.priority;
            file.ignore();

            getline(file, item.value);

            heap.push_back(item);
        }

        // Build heap
        for (int i = heap.size() / 2 - 1; i >= 0; i--) {
            heapifyDown(i);
        }
    }

public:

    PriorityQueue() {
        load();
    }


    // 1. INSERT
    int insert(string value, int priority) {

        Item item;

        item.id = nextId++;
        item.priority = priority;
        item.value = value;

        heap.push_back(item);

        heapifyUp(heap.size() - 1);

        save();

        return item.id;
    }


    // 2. EXTRACT MIN
    Item extract_min() {

        if (heap.empty())
            throw runtime_error("Queue is empty");

        Item result = heap[0];

        heap[0] = heap.back();
        heap.pop_back();

        if (!heap.empty())
            heapifyDown(0);

        save();

        return result;
    }


    // 3. EXTRACT MAX
    Item extract_max() {

        if (heap.empty())
            throw runtime_error("Queue is empty");

        int maxIndex = 0;

        for (int i = 1; i < heap.size(); i++) {
            if (heap[i].priority > heap[maxIndex].priority)
                maxIndex = i;
        }

        Item result = heap[maxIndex];

        heap[maxIndex] = heap.back();
        heap.pop_back();

        if (maxIndex < heap.size()) {
            heapifyDown(maxIndex);
            heapifyUp(maxIndex);
        }

        save();

        return result;
    }


    // 4. PEEK
    Item peek() {

        if (heap.empty())
            throw runtime_error("Queue is empty");

        return heap[0];
    }


    // 5. UPDATE
    void update(int id, int newPriority) {

        int index = findIndex(id);

        if (index == -1)
            throw runtime_error("Item not found");

        int oldPriority = heap[index].priority;

        heap[index].priority = newPriority;

        if (newPriority < oldPriority)
            heapifyUp(index);

        else if (newPriority > oldPriority)
            heapifyDown(index);

        save();
    }


    // 6. DELETE
    // C++ keyword "delete" cannot be used as a function name.
    void deleteItem(int id) {

        int index = findIndex(id);

        if (index == -1)
            throw runtime_error("Item not found");

        heap[index] = heap.back();
        heap.pop_back();

        if (index < heap.size()) {
            heapifyDown(index);
            heapifyUp(index);
        }

        save();
    }


    // 7. IS EMPTY
    bool is_empty() {
        return heap.empty();
    }
};


int main() {

    PriorityQueue pq;


    cout << "===== PRIORITY QUEUE =====\n";


    // INSERT
    int id1 = pq.insert("Task A", 5);
    int id2 = pq.insert("Task B", 2);
    int id3 = pq.insert("Task C", 8);
    int id4 = pq.insert("Task D", 1);

    cout << "\nInserted 4 tasks.\n";


    // PEEK
    cout << "\n--- PEEK ---\n";

    Item item = pq.peek();

    cout << "ID: " << item.id << endl;
    cout << "Priority: " << item.priority << endl;
    cout << "Value: " << item.value << endl;


    // UPDATE
    cout << "\n--- UPDATE ---\n";

    pq.update(id1, 0);

    cout << "Task A priority changed to 0.\n";


    // PEEK AGAIN
    cout << "\n--- PEEK AFTER UPDATE ---\n";

    item = pq.peek();

    cout << "ID: " << item.id << endl;
    cout << "Priority: " << item.priority << endl;
    cout << "Value: " << item.value << endl;


    // EXTRACT MIN
    cout << "\n--- EXTRACT MIN ---\n";

    item = pq.extract_min();

    cout << "ID: " << item.id << endl;
    cout << "Priority: " << item.priority << endl;
    cout << "Value: " << item.value << endl;


    // EXTRACT MAX
    cout << "\n--- EXTRACT MAX ---\n";

    item = pq.extract_max();

    cout << "ID: " << item.id << endl;
    cout << "Priority: " << item.priority << endl;
    cout << "Value: " << item.value << endl;


    // DELETE
    cout << "\n--- DELETE ---\n";

    pq.deleteItem(id2);

    cout << "Task B deleted.\n";


    // IS EMPTY
    cout << "\n--- IS EMPTY ---\n";

    if (pq.is_empty())
        cout << "Queue is empty.\n";
    else
        cout << "Queue is not empty.\n";


    return 0;
}