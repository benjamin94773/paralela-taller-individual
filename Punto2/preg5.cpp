#include <iostream>
#include <string>
using namespace std;

string caesar(string text, int k, bool decrypt) {
    string res = "";
    for (char c : text) {
        if (isalpha((unsigned char)c)) {
            char base = isupper(c) ? 'A' : 'a';
            if (decrypt)
                res += char((c - base - k + 26) % 26 + base);
            else
                res += char((c - base + k) % 26 + base);
        } else {
            res += c;
        }
    }
    return res;
}

int main(int argc, char* argv[]) {
    if (argc < 4) {
        cout << "Usage: ./prog encrypt|decrypt k \"text\"\n";
        return 1;
    }
    int k = stoi(argv[2]);
    string text = argv[3];
    bool decrypt = (string(argv[1]) == "decrypt");
    cout << caesar(text, k, decrypt) << endl;
    return 0;
}
