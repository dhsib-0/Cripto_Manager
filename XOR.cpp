#include "Xor.h"
#include <fstream>
#include <string>
#include <sstream>
#include <iomanip>
using namespace std;
XOR::XOR(){

}

string XOR::cifrado(int tam, string palabra, string Key) {
    string res = "";

    if (tam <= 0 || Key.empty()) {
        return "";
    }
    if (palabra.size() > tam * tam) {
        return "";
    }
    int a = 0;

    char **p = new char*[tam];

    for (int f = 0; f < tam; f++) {
        p[f] = new char[tam];
    }

    for (int f = 0; f < tam; f++) {
        for (int c = 0; c < tam; c++) {

            if (a < palabra.size()) {
                p[f][c] = palabra[a] ^ Key[a % Key.size()];

                res += p[f][c];

                a++;
            }
        }
    }

    for (int f = 0; f < tam; f++) {
        delete[] p[f];
    }

    delete[] p;

    return res;
}

string XOR::decifrado(int mov, string palabra,string Key){
    return cifrado(mov,palabra,Key);
}
void XOR::cifradotxt() {
    string arch, Key;
    string temp = "";
    int a = 0;
    char letra;
    cout << "Ingrese el tamano de la matriz:\n";
    cin >> a;
    cout << "Ingrese la llave del cifrado:\n";
    cin >> Key;
    cout << "Ingrese la ruta del archivo .txt a cifrar:\n";
    getline(cin >> ws, arch);
    ifstream p(arch, ios::binary);
    if (!p.is_open() || a <= 0 || Key.empty()) {
        cout << "Datos invalidos\n";
        return;
    }
    ofstream Archivo_salida("SALIDA_XOR.txt", ios::binary);

    while (p.get(letra)) {
        temp += letra;
        if (temp.size() == a * a) {
            Archivo_salida << cifrado(a, temp, Key);
            temp = "";
        }
    }
    if (!temp.empty()) {
        Archivo_salida << cifrado(a, temp, Key);
    }
    p.close();
    Archivo_salida.close();
    cout << "Se cifro el texto en SALIDA_XOR.txt\n";
}
void XOR::decifradotxt() {
    string arch, Key;
    string temp = "";
    int a = 0;
    char letra;

    cout << "Ingrese el tamano de la matriz:\n";
    cin >> a;

    cout << "Ingrese la llave del cifrado:\n";
    cin >> Key;

    cout << "Ingrese la ruta del archivo .txt a decifrar:\n";
    getline(cin >> ws, arch);

    ifstream p(arch, ios::binary);

    if (!p.is_open() || a <= 0 || Key.empty()) {
        cout << "Datos invalidos\n";
        return;
    }

    ofstream Archivo_salida("DECIFRADO_XOR.txt", ios::binary);

    while (p.get(letra)) {
        temp += letra;

        if (temp.size() == a * a) {
            Archivo_salida << decifrado(a, temp, Key);
            temp = "";
        }
    }

    if (!temp.empty()) {
        Archivo_salida << decifrado(a, temp, Key);
    }

    p.close();
    Archivo_salida.close();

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
string XOR::bytes(string palabra){
    string res ="";
    if(palabra.empty() || palabra.size() % 3 != 0){
        return "";
}
    for(int i = 0;i<palabra.size(); i+= 3){
    string parte = palabra.substr(i,3);

        for(int j = 0; j<parte.size(); j++){
        if(parte[j]<'0' || parte[j]> '9'){
                return "";
        }

        }
        int numero = stoi(parte);

        if(numero>255){
            return "";
        }

        res += static_cast<char>(numero);
    }
    return res;

}