#include <iostream>
#include <string>
#include <limits>
#include <iomanip>
#include "System.h"
#include "Ceasar.h"
#include "XOR.h"
#include "Vigenere.h"
#include "User.h"
using namespace std;

void print();
void printXOR();
void printCeasar();
void printVige();
void printAdmin();
void usados();

int vi = 0, xo = 0, ce = 0;


bool leerNumero(string mensaje, int &numero, int minimo, int maximo) {
    while (true) {
        cout << mensaje;
        if (cin >> numero) {
            if (numero >= minimo && numero <= maximo) {
                return true;
            }
        } else if (cin.eof()) {
            return false;
        }

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Numero invalido, intente nuevamente.\n";
    }
}

bool leerTexto(string mensaje, string &texto) {
    while (true) {
        cout << mensaje;
        if (!getline(cin >> ws, texto)) {
            return false;
        }
        if (!texto.empty()) {
            return true;
        }
        cout << "Ingrese un texto valido.\n";
    }
}

bool leerClaveVig(string mensaje, string &clave) {
    while (true) {
        if (!leerTexto(mensaje, clave)) {
            return false;
        }
        if (clave.find_first_not_of(
                "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz") == string::npos) {
            return true;
        }
        cout << "La llave solo debe contener letras.\n";
    }
}

bool leerDecimal(string &texto) {
    while (true) {
        if (!leerTexto("Ingrese el texto cifrado en decimal: ", texto)) {
            return false;
        }
        if (texto.size() % 3 == 0 &&
            texto.find_first_not_of("0123456789") == string::npos) {
            return true;
        }
        cout << "El texto debe tener grupos de 3 digitos (000 a 255).\n";
    }
}

System::System() {
}

void System::access() {
    int op = 0;
    string usuario, contra;

    do {
        cout << string(20, '=') << '\n';
        cout << "  CRIPTO MANAGER\n";
        cout << string(20, '=') << '\n';
        cout << "1. Iniciar Sesion\n";
        cout << "2. Registrar\n";
        cout << "3. Salir\n";

        if (!leerNumero("Eleccion: ", op, 1, 3)) return;

        switch (op) {
        case 1: {
            if (!leerTexto("Usuario: ", usuario)) return;
            if (!leerTexto("Contrasena: ", contra)) return;

            user u(usuario, contra);
            if (u.iniciar()) {
                string rol = u.ObtenerRol();

                MenuP(rol == "Admin" || rol == "Administrador");
            }
            break;
        }
        case 2: {
            if (!leerTexto("Nuevo usuario: ", usuario)) return;
            if (!leerTexto("Nueva contrasena: ", contra)) return;

            user u(usuario, contra);
            u.Reg();
            break;
        }
        case 3:
            cout << "Saliendo del programa...\n";
            break;
        }
    } while (op != 3);
}

void System::MenuP(bool admin) {
    int op = 0;
    int subop = 0;

    do {
        if (admin) printAdmin();
        else print();

        if (!leerNumero("Seleccione: ", op, 1, admin ? 7 : 4)) return;

        switch (op) {
        case 1: {
            Ceasar c;
            string palabra;
            int mov = 0;
            do {
                printCeasar();
                if (!leerNumero("Seleccione: ", subop, 1, 5)) return;

                switch (subop) {
                case 1: {
                    if (!leerTexto("Ingrese la palabra a cifrar: ", palabra)) return;
                    if (!leerNumero("Ingrese cuantos movimientos desea: ", mov, 0,
                                    numeric_limits<int>::max())) return;
                    string res = c.cifrado(mov, palabra, true);
                    cout << string(20, '=') << '\n';
                    cout << '\t' << res << '\n';
                    cout << string(20, '=') << '\n';
                    ce++;
                    break;
                }
                case 2:
                    if (!leerNumero("Ingrese cuantos movimientos desea: ", mov, 0,
                                    numeric_limits<int>::max())) return;
                    c.cifradotxt(mov);
                    ce++;
                    break;
                case 3: {
                    if (!leerTexto("Ingrese la palabra a decifrar: ", palabra)) return;
                    if (!leerNumero("Ingrese cuantos movimientos son para decifrar: ", mov, 0,
                                    numeric_limits<int>::max())) return;
                    string res = c.decifrado(mov, palabra, true);
                    cout << string(20, '=') << '\n';
                    cout << '\t' << res << '\n';
                    cout << string(20, '=') << '\n';
                    ce++;
                    break;
                }
                case 4:
                    if (!leerNumero("Ingrese cuantos movimientos desea: ", mov, 0,
                                    numeric_limits<int>::max())) return;
                    c.decifradotxt(mov);
                    ce++;
                    break;
                case 5:
                    break;
                }
            } while (subop != 5);
            break;
        }
        case 2: {
            XOR x;
            do {
                printXOR();
                if (!leerNumero("Seleccione: ", subop, 1, 5)) return;

                switch (subop) {
                case 1: {
                    string palabra, key;
                    int tam = 0;
                    if (!leerTexto("Ingrese la palabra a cifrar: ", palabra)) return;
                    if (!leerTexto("Ingrese la llave de la palabra: ", key)) return;
                    if (!leerNumero("Ingrese el tamano deseado de los bloques: ", tam, 1,
                                    numeric_limits<int>::max())) return;

                    string res = x.cifrado(tam, palabra, key);
                    if (res.empty()) {
                        cout << "Error al cifrar el texto.\n";
                        break;
                    }
                    cout << "Texto cifrado: ";
                    for (int i = 0; i < static_cast<int>(res.size()); i++) {
                        cout << setw(3) << setfill('0')
                        << static_cast<int>(static_cast<unsigned char>(res[i]));
                    }
                    cout << '\n';
                    xo++;
                    break;
                }
                case 2:
                    x.cifradotxt();
                    xo++;
                    break;
                case 3: {
                    string palabra, key;
                    int bloq = 0;
                    if (!leerDecimal(palabra)) return;
                    if (!leerTexto("Ingrese la llave: ", key)) return;
                    if (!leerNumero("Ingrese el tamano de los bloques: ", bloq, 1,
                                    numeric_limits<int>::max())) return;

                    string convertido = x.bytes(palabra);
                    if (convertido.empty()) {
                        cout << "Texto cifrado invalido (bytes fuera de 000-255).\n";
                        break;
                    }

                    string res = x.decifrado(bloq, convertido, key);
                    if (res.empty()) {
                        cout << "Error al descifrar el texto.\n";
                        break;
                    }
                    cout << "Texto descifrado: " << res << '\n';
                    xo++;
                    break;
                }
                case 4:
                    x.decifradotxt();
                    xo++;
                    break;
                case 5:
                    break;
                }
            } while (subop != 5);
            break;
        }
        case 3: {
            Vig v;
            do {
                printVige();
                if (!leerNumero("Seleccione: ", subop, 1, 5)) return;

                switch (subop) {
                case 1: {
                    string p, k;
                    if (!leerTexto("Favor ingrese la palabra a cifrar: ", p)) return;
                    if (!leerClaveVig("Favor ingrese la palabra llave para cifrar: ", k)) return;
                    cout << string(5, '-') << "Texto Cifrado" << string(5, '-') << '\n';
                    cout << v.cifrado(p, k) << '\n';
                    vi++;
                    break;
                }
                case 2:
                    v.cifradotxt();
                    vi++;
                    break;
                case 3: {
                    string c, k;
                    if (!leerTexto("Favor ingrese la palabra a decifrar: ", c)) return;
                    if (!leerClaveVig("Favor ingrese la palabra llave para el decifrado: ", k)) return;
                    cout << string(5, '-') << "Texto Decifrado" << string(5, '-') << '\n';
                    cout << v.decifrado(c, k) << '\n';
                    vi++;
                    break;
                }
                case 4:
                    v.decifradotxt();
                    vi++;
                    break;
                case 5:
                    break;
                }
            } while (subop != 5);
            break;
        }
        case 4:
            cout << "Cerrando sesion...\n";
            break;
        case 5:
            if (admin) {
                cout << "Eliminar usuario: pendiente de implementar.\n";
            }
            break;
        case 6:
            if (admin) usados();
            break;
        case 7:
            if (admin) {
                cout << "Historial de operaciones: pendiente de implementar.\n";
            }
            break;
        }
    } while (op != 4);
}

void print() {
    cout << string(20, '=') << '\n';
    cout << "CRIPTO MANAGER\n";
    cout << "1. Cifrado Cesar\n";
    cout << "2. Cifrado XOR\n";
    cout << "3. Cifrado Vigenere\n";
    cout << "4. Cerrar Sesion\n";
    cout << string(20, '=') << '\n';
}

void printAdmin() {
    cout << string(20, '=') << '\n';
    cout << "CRIPTO MANAGER - ADMIN\n";
    cout << "1. Cifrado Cesar\n";
    cout << "2. Cifrado XOR\n";
    cout << "3. Cifrado Vigenere\n";
    cout << "4. Cerrar Sesion\n";
    cout << "5. Eliminar Usuario\n";
    cout << "6. Estadisticas de Cifrados\n";
    cout << "7. Historial de Operaciones\n";
    cout << string(20, '=') << '\n';
}

void printCeasar() {
    cout << string(20, '=') << '\n';
    cout << "--CIFRADO CESAR--\n";
    cout << "1. Cifrar Texto\n";
    cout << "2. Cifrar Archivo.txt\n";
    cout << "3. Decifrar Texto\n";
    cout << "4. Decifrar Archivo.txt\n";
    cout << "5. Volver al Menu Principal\n";
    cout << string(20, '=') << '\n';
}

void printXOR() {
    cout << string(20, '=') << '\n';
    cout << "--CIFRADO XOR--\n";
    cout << "1. Cifrar Texto\n";
    cout << "2. Cifrar Archivo.txt\n";
    cout << "3. Decifrar Texto\n";
    cout << "4. Decifrar Archivo.txt\n";
    cout << "5. Volver al Menu Principal\n";
    cout << string(20, '=') << '\n';
}

void printVige() {
    cout << string(20, '=') << '\n';
    cout << "--CIFRADO Vigenere--\n";
    cout << "1. Cifrar Texto\n";
    cout << "2. Cifrar Archivo.txt\n";
    cout << "3. Decifrar Texto\n";
    cout << "4. Decifrar Archivo.txt\n";
    cout << "5. Volver al Menu Principal\n";
    cout << string(20, '=') << '\n';
}


void usados(){
    cout<<"Cifrado |"<<string (8 ,' ')<<"|Cesar|"<<string (8 ,' ')<<"|XOR|"<<string (8 ,' ')<<"|Viginiere|"<<endl;
    cout<<"Cantidad|"<<string (8 ,' ')<<ce<<string (8 ,' ')<<xo<<string (8 ,' ')<<vi<<endl;
    cout<<"Total:"<<ce+xo+vi<<endl;
}
