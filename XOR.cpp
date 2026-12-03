
#include "Xor.h"
#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <iomanip>
#include <limits>
using namespace std;

XOR::XOR() {

}

string XOR::cifrado(int tam, string palabra, string Key) {
    string res = "";

    if (tam <= 0 || Key.empty()) {
        return "";
    }

    int filas = palabra.size() / tam;

    if (palabra.size() % tam != 0) {
        filas++;
    }

    int a = 0;

    char **p = new char*[filas];

    for (int f = 0; f < filas; f++) {
        p[f] = new char[tam];
    }

    for (int f = 0; f < filas; f++) {
        for (int c = 0; c < tam; c++) {

            if (a < palabra.size()) {
                p[f][c] = palabra[a] ^ Key[a % Key.size()];

                res += p[f][c];

                a++;
            }
        }
    }

    for (int f = 0; f < filas; f++) {
        delete[] p[f];
    }

    delete[] p;

    return res;
}

string XOR::decifrado(int mov, string palabra, string Key) {
    return cifrado(mov, palabra, Key);
}

void XOR::cifradotxt() {
    string arch, Key;
    string temp = "";
    int a = 0;
    char letra;

    cout << "Ingrese el tamano de los bloques:\n";
    cin >> a;

    while (cin.fail() || a <= 0) {
        if (cin.eof()) {
            return;
        }

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Ingrese un tamano de bloque valido:\n";
        cin >> a;
    }

    cout << "Ingrese la llave del cifrado:\n";
    cin >> Key;

    while (cin.fail() || Key.empty()) {
        if (cin.eof()) {
            return;
        }

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Ingrese una llave valida:\n";
        cin >> Key;
    }

    cout << "Ingrese la ruta del archivo .txt a cifrar:\n";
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

    ifstream p(arch, ios::binary);

    while (!p.is_open()) {
        cout << "Error al abrir el archivo\n";
        cout << "Ingrese nuevamente la ruta:\n";

        if (!getline(cin >> ws, arch)) {
            return;
        }

        p.clear();
        p.open(arch, ios::binary);
    }

    ofstream Archivo_salida("SALIDA_XOR.txt", ios::binary);

    if (!Archivo_salida.is_open()) {
        cout << "Error al crear el archivo de salida\n";
        return;
    }

    while (p.get(letra)) {
        temp += letra;

        if (temp.size() == a) {
            Archivo_salida << cifrado(a, temp, Key);
            temp = "";
        }
    }

    if (p.bad()) {
        cout << "Error al leer el archivo\n";
        return;
    }

    if (!temp.empty()) {
        Archivo_salida << cifrado(a, temp, Key);
    }

    p.close();
    Archivo_salida.close();

    if (Archivo_salida.fail()) {
        cout << "Error al guardar el archivo\n";
        return;
    }

    cout << "Se cifro el texto en SALIDA_XOR.txt\n";
}

void XOR::decifradotxt() {
    string arch, Key;
    string temp = "";
    int a = 0;
    char letra;

    cout << "Ingrese el tamano de los bloques:\n";
    cin >> a;

    while (cin.fail() || a <= 0) {
        if (cin.eof()) {
            return;
        }

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Ingrese un tamano de bloque valido:\n";
        cin >> a;
    }

    cout << "Ingrese la llave del cifrado:\n";
    cin >> Key;

    while (cin.fail() || Key.empty()) {
        if (cin.eof()) {
            return;
        }

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Ingrese una llave valida:\n";
        cin >> Key;
    }

    cout << "Ingrese la ruta del archivo .txt a decifrar:\n";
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

    ifstream p(arch, ios::binary);

    while (!p.is_open()) {
        cout << "Error al abrir el archivo\n";
        cout << "Ingrese nuevamente la ruta:\n";

        if (!getline(cin >> ws, arch)) {
            return;
        }

        p.clear();
        p.open(arch, ios::binary);
    }

    ofstream Archivo_salida("DECIFRADO_XOR.txt", ios::binary);

    if (!Archivo_salida.is_open()) {
        cout << "Error al crear el archivo de salida\n";
        return;
    }

    while (p.get(letra)) {
        temp += letra;

        if (temp.size() == a) {
            Archivo_salida << decifrado(a, temp, Key);
            temp = "";
        }
    }

    if (p.bad()) {
        cout << "Error al leer el archivo\n";
        return;
    }

    if (!temp.empty()) {
        Archivo_salida << decifrado(a, temp, Key);
    }

    p.close();
    Archivo_salida.close();

    if (Archivo_salida.fail()) {
        cout << "Error al guardar el archivo\n";
        return;
    }

    cout << "Se decifro el texto en DECIFRADO_XOR.txt\n";
}

string XOR::hexa(string palabra) {
    stringstream res;

    for (int i = 0; i < palabra.size(); i++) {
        res << hex << uppercase << setw(2)
        << setfill('0')
        << static_cast<int>(
               static_cast<unsigned char>(palabra[i]));
    }

    return res.str();
}

string XOR::bytes(string palabra) {
    string res = "";

    if (palabra.empty() || palabra.size() % 3 != 0) {
        return " Valor no aceptado";
    }

    for (int i = 0; i < palabra.size(); i += 3) {
        string parte = palabra.substr(i, 3);

        for (int j = 0; j < parte.size(); j++) {
            if (parte[j] < '0' || parte[j] > '9') {
                return " Valor no Aceptado";
            }
        }

        int numero = stoi(parte);

        if (numero > 255) {
            return " Valor no aceptado";
        }

        res += static_cast<char>(numero);
    }

    return res;
}
