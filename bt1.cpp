#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

void createMatrix(string key, char matrix[5][5]) {
    string alphabet = "ABCDEFGHIKLMNOPQRSTUVWXYZ"; 
    string usedChars = "";
    
    for (char &c : key) {
        c = toupper(c);
        if (c == 'J') c = 'I';
        if (usedChars.find(c) == string::npos && isalpha(c)) {
            usedChars += c;
        }
    }
    
    for (char c : alphabet) {
        if (usedChars.find(c) == string::npos) {
            usedChars += c;
        }
    }
    
    int k = 0;
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            matrix[i][j] = usedChars[k++];
        }
    }
}

string formatPlaintext(string text) {
    string formatted = "";
    for (char c : text) {
        if (isalpha(c)) {
            c = toupper(c);
            if (c == 'J') c = 'I';
            formatted += c;
        }
    }
    
    string result = "";
    for (size_t i = 0; i < formatted.length(); i++) {
        result += formatted[i];
        if (i + 1 < formatted.length() && formatted[i] == formatted[i+1]) {
            result += 'X'; 
        } else if (i + 1 < formatted.length()) {
            result += formatted[i+1];
            i++;
        }
    }
    
    if (result.length() % 2 != 0) {
        result += 'X'; 
    }
    return result;
}

void findPosition(char matrix[5][5], char c, int &row, int &col) {
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            if (matrix[i][j] == c) {
                row = i;
                col = j;
                return;
            }
        }
    }
}

string encrypt(string plaintext, string key) {
    char matrix[5][5];
    createMatrix(key, matrix);
    string text = formatPlaintext(plaintext);
    string ciphertext = "";
    
    for (size_t i = 0; i < text.length(); i += 2) {
        int r1, c1, r2, c2;
        findPosition(matrix, text[i], r1, c1);
        findPosition(matrix, text[i+1], r2, c2);
        
        if (r1 == r2) {
            ciphertext += matrix[r1][(c1 + 1) % 5];
            ciphertext += matrix[r2][(c2 + 1) % 5];
        } else if (c1 == c2) {
            ciphertext += matrix[(r1 + 1) % 5][c1];
            ciphertext += matrix[(r2 + 1) % 5][c2];
        } else {
            ciphertext += matrix[r1][c2];
            ciphertext += matrix[r2][c1];
        }
    }
    return ciphertext;
}

int main() {
    string key = "MONARCHY"; 
    string plaintext = "Do you like to study a Cryptography course";
    
    cout << "--- CHAY THU THUAT TOAN PLAYFAIR ---" << endl;
    cout << "Key (Khoa): " << key << endl;
    
    char matrix[5][5];
    createMatrix(key, matrix);
    cout << "Ma tran 5x5:" << endl;
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            cout << matrix[i][j] << " ";
        }
        cout << endl;
    }
    
    cout << "\nPlaintext ban dau: " << plaintext << endl;
    string formatted_pt = formatPlaintext(plaintext);
    cout << "Plaintext da format (chia cap): ";
    for (size_t i = 0; i < formatted_pt.length(); i+=2) {
        cout << formatted_pt.substr(i, 2) << " ";
    }
    cout << endl;
    
    string ciphertext = encrypt(plaintext, key);
    cout << "\n=> Ciphertext (Ban ro da ma hoa): ";
    for (size_t i = 0; i < ciphertext.length(); i+=2) {
        cout << ciphertext.substr(i, 2) << " ";
    }
    cout << endl;
    
    return 0;
}