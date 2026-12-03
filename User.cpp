#include "User.h"
#include "fstream"
#include "iostream"

using namespace std;
user::user(string u,string c){
    inicio = nullptr;
    this->c=c;
    this->u=u;

    ifstream arch("USERS.txt");

    string usuario,contra,rol;
    bool existeAdmin = false;

    while(arch>>usuario>>contra>>rol){
        nodo * n = new nodo;

        n->usuario = usuario;
        n->contra = contra;
        n->rol = rol;
        n->sig = inicio;
        inicio = n;

        if(usuario == "admin01"){
            existeAdmin = true;

        }
    }
    arch.close();
    if(!existeAdmin){
        ofstream guardar("USERS.txt", ios::app);

        if (guardar.is_open()) {
            guardar << "admin01 dhsib2006 Admin\n";
            guardar.close();

            nodo* admin = new nodo;

            admin->usuario = "admin01";
            admin->contra = "dhsib2006";
            admin->rol = "Admin";

            admin->sig = inicio;
            inicio = admin;
        }
    }

}
bool user::iniciar(){
    nodo * temp =inicio;


    while(temp != nullptr){
        if(temp->usuario == "admin01" && temp->contra == "dhsib2006"){

        }
        if(temp->usuario == u && temp->contra == c){

            rolActual = temp->rol;
            cout<<"Incicio de Sesion Exitoso\n";
            cout<<"Bienvenido:"<<temp->usuario<<endl;

            cout<<"Rol:"<<temp->rol<<endl;

            return true;
        }

    }

    cout<<"Usuario o contrasena incorrectos\n";
    return false;
}

void user::Reg() {
    nodo* temp = inicio;


    while (temp != nullptr) {

        if (temp->usuario == u) {
            cout << "El usuario ya existe\n";
            return;
        }

        temp = temp->sig;
    }

    ofstream arch("USERS.txt", ios::app);

    if (!arch.is_open()) {
        cout << "Error al abrir USERS.txt\n";
        return;
    }


    arch << u << " " << c << "\n";

    arch.close();

    if (arch.fail()) {
        cout << "Error al guardar el usuario\n";
        return;
    }


    nodo* nuevo = new nodo;

    nuevo->usuario = u;
    nuevo->contra = c;
    nuevo->rol = "Usuario";
    nuevo->sig = nullptr;

    if (inicio == nullptr) {
        inicio = nuevo;
    }
    else {
        nodo* temp = inicio;

        while (temp->sig != nullptr) {
            temp = temp->sig;
        }

        temp->sig = nuevo;
    }

    cout << "\n";
    cout << "===Usuario Registrado===";
    cout << "\n";
}

user::~user(){
    nodo * temp;

    while(inicio != nullptr){
        temp = inicio;
        inicio = inicio ->sig;
        delete temp;

    }
}

 string user::ObtenerRol(){
    return rolActual;
}


