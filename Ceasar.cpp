#include "Ceasar.h"
#include <iostream>
#include <fstream>
#include <string>
#include <cmath>
#include <limits>
using namespace std;

Ceasar::Ceasar() {

}

string Ceasar::cifrado(int mov, string palabra, bool ver) {
    char temp;
    string res = "";

    mov = mov % 26;

    for (int i = 0; i < palabra.size(); i++) {
        temp = palabra[i];

        if (temp >= 'A' && temp <= 'Z') {
            temp = 'A' + (temp - 'A' + mov) % 26;
        }
        else if (temp >= 'a' && temp <= 'z') {
            temp = 'a' + (temp - 'a' + mov) % 26;
        }

        res += temp;
    }

    return res;
}

string Ceasar::decifrado(int mov, string palabra, bool ver) {
    char temp;
    string res = "";

    mov = mov % 26;

    for (int i = 0; i < palabra.size(); i++) {
        temp = palabra[i];

        if (temp >= 'A' && temp <= 'Z') {
            temp = 'A' + (temp - 'A' - mov + 26) % 26;
        }
        else if (temp >= 'a' && temp <= 'z') {
            temp = 'a' + (temp - 'a' - mov + 26) % 26;
        }

        res += temp;
    }

    return res;
}

void Ceasar::cifradotxt(int mov) {
    string arch;
    string texto;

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

    ifstream palabra(arch);

    while (!palabra.is_open()) {
        cout << "Error al abrir el archivo\n";
        cout << "Ingrese nuevamente la ruta:\n";

        if (!getline(cin >> ws, arch)) {
            return;
        }

        palabra.clear();
        palabra.open(arch);
    }

    ofstream res("Salida_Cesar.txt");

    if (!res.is_open()) {
        cout << "Error al crear el archivo de salida\n";
        return;
    }

    while (getline(palabra, texto)) {
        res << cifrado(mov, texto, false);

        if (!palabra.eof()) {
            res << '\n';
        }
    }

    palabra.close();
    res.close();

    cout << "Ya se cifro el texto en Salida_Cesar.txt\n";
}

void Ceasar::decifradotxt(int mov) {
    string arch;
    string texto;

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

    ifstream palabra(arch);

    while (!palabra.is_open()) {
        cout << "Error al abrir el archivo\n";
        cout << "Ingrese nuevamente la ruta:\n";

        if (!getline(cin >> ws, arch)) {
            return;
        }

        palabra.clear();
        palabra.open(arch);
    }

    ofstream res("Decifrado_Ceasar.txt");

    if (!res.is_open()) {
        cout << "Error al crear el archivo de salida\n";
        return;
    }

    while (getline(palabra, texto)) {
        res << decifrado(mov, texto, false);

        if (!palabra.eof()) {
            res << '\n';
        }
    }

    palabra.close();
    res.close();

    cout << "Ya se decifro el texto en Decifrado_Ceasar.txt\n";
}
