#include <iostream>
#include <string>
#include "System.h"
#include "Ceasar.h"
#include "XOR.h"
#include <limits>
#include <iomanip>
#include "Vigenere.h"
using namespace std;
void print();
void printXOR();
void printCeasar();
void printVige();
System::System(){

}

void System::MenuP() {
    int op = 0;
    int subop = 0;

    do {
        print();
        cin >> op;

        while (cin.fail() || op < 1 || op > 4) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            system("cls");

            cout << "Error: Numero invalido, intente nuevamente\n";

            print();
            cin >> op;
        }

        switch (op) {

        // Opciones Ceasar
        case 1: {
            Ceasar c;
            string palabra;
            int mov;

            do {
                printCeasar();
                cin >> subop;

                while (cin.fail() || subop < 1 || subop > 5) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    system("cls");

                    cout << "Opcion invalida\n";

                    printCeasar();
                    cin >> subop;
                }

                switch (subop) {

                case 1: {
                    cout << "Ingrese la palabra a cifrar: ";
                    getline(cin >> ws, palabra);

                    while (cin.fail() || palabra.empty()) {
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');

                        cout << "Ingrese una palabra valida: ";
                        getline(cin >> ws, palabra);
                    }

                    cout << "Ingrese cuantos movimientos desea: ";
                    cin >> mov;

                    while (cin.fail() || mov < 0) {
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');

                        cout << "Ingrese un movimiento valido: ";
                        cin >> mov;
                    }

                    string res = c.cifrado(mov, palabra, true);

                    cout << string(20, '=') << "\n";
                    cout << "\t" << res << "\n";
                    cout << string(20, '=') << "\n";

                    break;
                }

                case 2: {
                    cout << "Ingrese cuantos movimientos desea: ";
                    cin >> mov;

                    while (cin.fail() || mov < 0) {
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');

                        cout << "Ingrese un movimiento valido: ";
                        cin >> mov;
                    }

                    c.cifradotxt(mov);

                    break;
                }

                case 3: {
                    cout << "Ingrese la palabra a decifrar: ";
                    getline(cin >> ws, palabra);

                    while (cin.fail() || palabra.empty()) {
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');

                        cout << "Ingrese una palabra valida: ";
                        getline(cin >> ws, palabra);
                    }

                    cout << "Ingrese cuantos movimientos son para decifrar: ";
                    cin >> mov;

                    while (cin.fail() || mov < 0) {
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');

                        cout << "Ingrese un movimiento valido: ";
                        cin >> mov;
                    }

                    string res = c.decifrado(mov, palabra, true);

                    cout << string(20, '=') << "\n";
                    cout << "\t" << res << "\n";
                    cout << string(20, '=') << "\n";

                    break;
                }

                case 4: {
                    cout << "Ingrese cuantos movimientos desea: ";
                    cin >> mov;

                    while (cin.fail() || mov < 0) {
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');

                        cout << "Ingrese un movimiento valido: ";
                        cin >> mov;
                    }

                    c.decifradotxt(mov);

                    break;
                }

                case 5: {
                    break;
                }
                }

            } while (subop != 5);

            break;
        }

        // Opciones XOR
        case 2: {
            XOR x;

            do {
                printXOR();
                cin >> subop;

                while (cin.fail() || subop < 1 || subop > 5) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');

                    cout << "Opcion invalida\n";

                    printXOR();
                    cin >> subop;
                }

                switch (subop) {

                case 1: {
                    string palabra, key;

                    cout << "Ingrese la palabra a cifrar: ";
                    getline(cin >> ws,palabra);

                    while (cin.fail() || palabra.empty()) {
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');

                        cout << "Ingrese una palabra valida: ";
                        getline(cin >> ws,palabra);
                    }

                    cout << "Ingrese la llave de la palabra: ";
                   getline(cin >> ws,key);

                    while (cin.fail() || key.empty()) {
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');

                        cout << "Ingrese una llave valida: ";
                       getline(cin >> ws,key);
                    }

                    string res = x.cifrado(3, palabra, key);

                    cout << "Texto cifrado: ";

                    for (int i = 0; i < res.size(); i++) {
                        cout << setw(3) << setfill('0')
                        << static_cast<int>(
                            static_cast<unsigned char>(res[i]));
                    }

                    cout << endl;

                    break;
                }

                case 2: {
                    x.cifradotxt();

                    break;
                }

                case 3: {
                    string palabra;
                    string key;
                    int bloq;

                    cout << "Ingrese el texto cifrado en decimal: ";
                    cin >> palabra;

                    while (cin.fail() || palabra.empty() ||
                           palabra.size() % 3 != 0 ||
                           palabra.find_first_not_of("0123456789") != string::npos) {

                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');

                        cout << "Ingrese un texto cifrado valido: ";
                        cin >> palabra;
                    }

                    cout << "Ingrese la llave: ";
                    cin >> key;

                    while (cin.fail() || key.empty()) {
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');

                        cout << "Ingrese una llave valida: ";
                        cin >> key;
                    }

                    cout << "Ingrese el tamano de la matriz: ";
                    cin >> bloq;

                    while (cin.fail() || bloq <= 0) {
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');

                        cout << "Ingrese un tamano valido: ";
                        cin >> bloq;
                    }

                    string convertido = x.bytes(palabra);

                    if (convertido.empty() ||
                        convertido.size() > 1LL * bloq * bloq) {
                        cout << "Texto cifrado invalido o matriz insuficiente\n";
                        break;
                    }

                    string res = x.decifrado(bloq, convertido, key);

                    cout << "Texto descifrado: " << res << endl;

                    break;
                }

                case 4: {
                    x.decifradotxt();

                    break;
                }

                case 5: {
                    break;
                }
                }

            } while (subop != 5);

            break;
        }

        // Opciones Vigenere
        case 3: {
            Vig v;

            do {
                printVige();
                cin >> subop;

                while (cin.fail() || subop < 1 || subop > 5) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');

                    cout << "Opcion invalida\n";

                    printVige();
                    cin >> subop;
                }

                switch (subop) {

                case 1: {
                    string p = "", k = "";

                    cout << "Favor ingrese la palabra a cifrar:\n";
                    getline(cin >> ws, p);

                    while (cin.fail() || p.empty()) {
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');

                        cout << "Ingrese una palabra valida: ";
                        getline(cin >> ws, p);
                    }

                    cout << "Favor ingrese la palabra llave para cifrar:\n";
                    cin >> k;

                    while (cin.fail() || k.empty() ||
                           k.find_first_not_of(
                               "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
                               "abcdefghijklmnopqrstuvwxyz") != string::npos) {

                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');

                        cout << "La llave solo debe contener letras: ";
                        cin >> k;
                    }

                    cout << string(5, '-') << "Texto Cifrado"
                         << string(5, '-') << "\n";

                    cout << v.cifrado(p, k) << "\n";

                    break;
                }

                case 2: {
                    v.cifradotxt();

                    break;
                }

                case 3: {
                    string c = "", k = "";

                    cout << "Favor ingrese la palabra a decifrar:\n";
                    getline(cin >> ws, c);

                    while (cin.fail() || c.empty()) {
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');

                        cout << "Ingrese una palabra valida: ";
                        getline(cin >> ws, c);
                    }

                    cout << "Favor ingrese la palabra llave para el decifrado:\n";
                    cin >> k;

                    while (cin.fail() || k.empty() ||
                           k.find_first_not_of(
                               "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
                               "abcdefghijklmnopqrstuvwxyz") != string::npos) {

                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');

                        cout << "La llave solo debe contener letras: ";
                        cin >> k;
                    }

                    cout << string(5, '-') << "Texto Decifrado"
                         << string(5, '-') << "\n";

                    cout << v.decifrado(c, k) << "\n";

                    break;
                }

                case 4: {
                    v.decifradotxt();

                    break;
                }

                case 5: {
                    break;
                }
                }

            } while (subop != 5);

            break;
        }

        case 4: {
            cout << "Saliendo del programa...\n";

            break;
        }
        }

    } while (op != 4);
}
void printVige(){
    cout<<string(20,'=')<<"\n";
    cout<<"--CIFRADO Vigenere--\n";
    cout<<"1. Cifrar Texto\n";
    cout<<"2. Cifrar Archivo.txt\n";
    cout<<"3. Decifrar Texto\n";
    cout<<"4. Decifrar Archivo.txt\n";
    cout<<"5. Volver al Menu Principal\n";
    cout<<string(20,'=')<<"\n";
    cout<<"Seleccione: ";

}

void print() {
    cout << string(20, '=') << "\n";
    cout << "CRIPTO MANAGER\n";
    cout << "1. Cifrado Cesar\n";
    cout << "2. Cifrado XOR\n";
    cout << "3. Cifrado Vigenere\n";
    cout << "4. Salir\n";
    cout << string(20, '=') << "\n";
    cout << "Seleccione: ";
}

void printCeasar() {
    cout << string(20, '=') << "\n";
    cout << "--CIFRADO CESAR--\n";
    cout << "1. Cifrar Texto\n";
    cout << "2. Cifrar Archivo.txt\n";
    cout << "3. Decifrar Texto\n";
    cout << "4. Decifrar Archivo.txt\n";
    cout << "5. Volver al Menu Principal\n";
    cout << string(20, '=') << "\n";
    cout << "Seleccione: ";
}

void printXOR() {
    cout << string(20, '=') << "\n";
    cout << "--CIFRADO XOR--\n";
    cout << "1. Cifrar Texto\n";
    cout << "2. Cifrar Archivo.txt\n";
    cout << "3. Decifrar Texto\n";
    cout << "4. Decifrar Archivo.txt\n";
    cout << "5. Volver al Menu Principal\n";
    cout << string(20, '=') << "\n";
    cout << "Seleccione: ";
}

