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
    string res = "";

    mov = mov % 95;

    for (int i = 0; i < palabra.size(); i++) {


        if (i + 1 < palabra.size() &&
            static_cast<unsigned char>(palabra[i]) == 0xC3) {

            unsigned char siguiente = palabra[i + 1];

            if (siguiente == 0xB1) {
                res += "Ñ";
                i++;
                continue;
            }
            else if (siguiente == 0x91) {
                res += "ñ";
                i++;
                continue;
            }
        }

        unsigned char temp = palabra[i];

        if (temp >= 32 && temp <= 126) {
            temp = 32 + (temp - 32 + mov) % 95;
        }

        res += static_cast<char>(temp);
    }

    return res;
}



string Ceasar::decifrado(int mov, string palabra, bool ver) {
    string res = "";

    mov = mov % 95;

    for (int i = 0; i < palabra.size(); i++) {


        if (i + 1 < palabra.size() &&
            static_cast<unsigned char>(palabra[i]) == 0xC3) {

            unsigned char siguiente = palabra[i + 1];

            if (siguiente == 0xB1) {
                res += "Ñ";
                i++;
                continue;
            }
            else if (siguiente == 0x91) {
                res += "ñ";
                i++;
                continue;
            }
        }

        unsigned char temp = palabra[i];

        if (temp >= 32 && temp <= 126) {
            temp = 32 + (temp - 32 - mov + 95) % 95;
        }

        res += static_cast<char>(temp);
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
