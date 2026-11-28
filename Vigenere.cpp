#include "Vigenere.h"
#include <iostream>
#include <string>
#include <cctype>
#include <fstream>
#include <limits>
using namespace std;

string Vig::cifrado(string p, string k) {
    string res = "";
    const int a = 26;
    int j = 0;

    if (k.empty()) {
        return "";
    }

    for (int i = 0; i < p.size(); i++) {
        char temp = p[i];

        if (temp >= 'A' && temp <= 'Z') {
            temp = 'A' + ((toupper(temp) - 'A') +
                          (toupper(k[j % k.size()]) - 'A')) % a;
            j++;
        }
        else if (temp >= 'a' && temp <= 'z') {
            temp = 'a' + ((tolower(temp) - 'a') +
                          (tolower(k[j % k.size()]) - 'a')) % a;
            j++;
        }

        res += temp;
    }

    return res;
}

string Vig::decifrado(string c, string k) {
    string res = "";
    const int a = 26;
    int j = 0;

    if (k.empty()) {
        return "";
    }

    for (int i = 0; i < c.size(); i++) {
        char temp = c[i];

        if (temp >= 'A' && temp <= 'Z') {
            temp = 'A' + (temp - toupper(k[j % k.size()]) + a) % a;
            j++;
        }
        else if (temp >= 'a' && temp <= 'z') {
            temp = 'a' + (temp - tolower(k[j % k.size()]) + a) % a;
            j++;
        }

        res += temp;
    }

    return res;
}

void Vig::cifradotxt() {
    string arch, texto, Key;
    char letra;

    cout << "Ingrese la llave del cifrado:\n";
    cin >> Key;

    while (cin.fail() || Key.empty() ||
           Key.find_first_not_of(
               "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
               "abcdefghijklmnopqrstuvwxyz") != string::npos) {

        if (cin.eof()) {
            return;
        }

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Llave invalida, solo ingrese letras:\n";
        cin >> Key;
    }

    cout << "Ingrese la ruta del archivo a cifrar:\n";
    getline(cin >> ws, arch);

    while (cin.fail() || arch.empty()) {
        if (cin.eof()) {
            return;
        }

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Ingrese una ruta valida:\n";
        getline(cin >> ws, arch);
    }

    ifstream palabra(arch, ios::binary);

    while (!palabra.is_open()) {
        cout << "Error al abrir el archivo\n";
        cout << "Ingrese nuevamente la ruta:\n";

        if (!getline(cin >> ws, arch)) {
            return;
        }

        palabra.clear();
        palabra.open(arch, ios::binary);
    }

    while (palabra.get(letra)) {
        texto += letra;
    }

    if (palabra.bad()) {
        cout << "Error al leer el archivo\n";
        return;
    }

    palabra.close();

    ofstream salida("SALIDA_VIGENERE.txt", ios::binary);

    if (!salida.is_open()) {
        cout << "Error al crear el archivo\n";
        return;
    }

    salida << cifrado(texto, Key);
    salida.close();

    if (salida.fail()) {
        cout << "Error al guardar el archivo\n";
        return;
    }

    cout << "Ya se cifro el texto en SALIDA_VIGENERE.txt\n";
}

void Vig::decifradotxt() {
    string arch, texto, Key;
    char letra;

    cout << "Ingrese la llave del cifrado:\n";
    cin >> Key;

    while (cin.fail() || Key.empty() ||
           Key.find_first_not_of(
               "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
               "abcdefghijklmnopqrstuvwxyz") != string::npos) {

        if (cin.eof()) {
            return;
        }

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Llave invalida, solo ingrese letras:\n";
        cin >> Key;
    }

    cout << "Ingrese la ruta del archivo a decifrar:\n";
    getline(cin >> ws, arch);

    while (cin.fail() || arch.empty()) {
        if (cin.eof()) {
            return;
        }

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Ingrese una ruta valida:\n";
        getline(cin >> ws, arch);
    }

    ifstream palabra(arch, ios::binary);

    while (!palabra.is_open()) {
        cout << "Error al abrir el archivo\n";
        cout << "Ingrese nuevamente la ruta:\n";

        if (!getline(cin >> ws, arch)) {
            return;
        }

        palabra.clear();
        palabra.open(arch, ios::binary);
    }

    while (palabra.get(letra)) {
        texto += letra;
    }

    if (palabra.bad()) {
        cout << "Error al leer el archivo\n";
        return;
    }

    palabra.close();

    ofstream salida("DECIFRADO_VIGENERE.txt", ios::binary);

    if (!salida.is_open()) {
        cout << "Error al crear el archivo\n";
        return;
    }

    salida << decifrado(texto, Key);
    salida.close();

    if (salida.fail()) {
        cout << "Error al guardar el archivo\n";
        return;
    }

    cout << "Ya se decifro el texto en DECIFRADO_VIGENERE.txt\n";
}