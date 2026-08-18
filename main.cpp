#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <fstream>
#include <cstring>
#include <unistd.h>

using namespace std;

struct Record {
    char key[65];
    int value;

    bool operator<(const Record& other) const {
        int cmp = strcmp(key, other.key);
        if (cmp != 0) return cmp < 0;
        return value < other.value;
    }
    bool operator==(const Record& other) const {
        return strcmp(key, other.key) == 0 && value == other.value;
    }
};

int get_bucket(const string& key) {
    unsigned long hash = 5381;
    for (char c : key) {
        hash = ((hash << 5) + hash) + c;
    }
    return hash % 20;
}

void insert(const string& key, int value) {
    int bucket = get_bucket(key);
    string filename = "bucket_" + to_string(bucket) + ".bin";
    
    vector<Record> records;
    ifstream ifs(filename, ios::binary);
    if (ifs) {
        Record r;
        while (ifs.read((char*)&r, sizeof(Record))) {
            records.push_back(r);
        }
        ifs.close();
    }

    Record new_rec;
    memset(new_rec.key, 0, sizeof(new_rec.key));
    strncpy(new_rec.key, key.c_str(), 64);
    new_rec.value = value;

    auto it = lower_bound(records.begin(), records.end(), new_rec);
    if (it != records.end() && *it == new_rec) {
        return; // Already exists, no need to rewrite the file if it hasn't changed
    }

    records.insert(it, new_rec);

    ofstream ofs(filename, ios::binary | ios::trunc);
    for (const auto& rec : records) {
        ofs.write((char*)&rec, sizeof(Record));
    }
}

void remove(const string& key, int value) {
    int bucket = get_bucket(key);
    string filename = "bucket_" + to_string(bucket) + ".bin";
    
    vector<Record> records;
    ifstream ifs(filename, ios::binary);
    if (!ifs) return;
    
    Record r;
    while (ifs.read((char*)&r, sizeof(Record))) {
        records.push_back(r);
    }
    ifs.close();

    Record target;
    memset(target.key, 0, sizeof(target.key));
    strncpy(target.key, key.c_str(), 64);
    target.value = value;

    auto it = lower_bound(records.begin(), records.end(), target);
    if (it != records.end() && *it == target) {
        records.erase(it);
        ofstream ofs(filename, ios::binary | ios::trunc);
        for (const auto& rec : records) {
            ofs.write((char*)&rec, sizeof(Record));
        }
    }
}

void find(const string& key) {
    int bucket = get_bucket(key);
    string filename = "bucket_" + to_string(bucket) + ".bin";
    ifstream ifs(filename, ios::binary);
    if (!ifs) {
        cout << "null" << endl;
        return;
    }

    vector<int> values;
    Record r;
    while (ifs.read((char*)&r, sizeof(Record))) {
        if (strcmp(r.key, key.c_str()) == 0) {
            values.push_back(r.value);
        }
    }
    ifs.close();

    if (values.empty()) {
        cout << "null" << endl;
    } else {
        sort(values.begin(), values.end());
        for (size_t i = 0; i < values.size(); ++i) {
            cout << values[i] << (i == values.size() - 1 ? "" : " ");
        }
        cout << endl;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;
    while (n--) {
        string cmd;
        cin >> cmd;
        if (cmd == "insert") {
            string key;
            int value;
            cin >> key >> value;
            insert(key, value);
        } else if (cmd == "delete") {
            string key;
            int value;
            cin >> key >> value;
            remove(key, value);
        } else if (cmd == "find") {
            string key;
            cin >> key;
            find(key);
        }
    }
    return 0;
}
