#include <iostream>
#include <string>
#include "System.h"
#include "Ceasar.h"
#include "XOR.h"
#include <limits>
#include <iomanip>
using namespace std;
void print();
void printXOR();
void printCeasar();
System::System(){

}

void System::MenuP(){
    int op = 0;
    do{
        op =0;
        print();
        cin>> op;

        while(cin.fail()){
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(),'\n');
            system("cls");
            cout<<"\nError: Numero Invalido Favor intente nuevamenete\n";


            print();
            cin>>op;

        }
        switch(op){

        case 1:{
            Ceasar c;
            string palabra;
            int mov;
            printCeasar();
            cin>> op;

            while(cin.fail()){
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(),'\n');
                system("cls");
                cout<<"\nError: Numero Invalido Favor intente nuevamenete\n";


                printCeasar();
                cin>>op;
            }
            //Opciones Ceasar
            switch (op) {
            case 1:{

                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                cout << "Ingrese la palabra a cifrar: ";
                getline(cin, palabra);

                cout << "Ingrese cuantos movimientos desea: ";
                cin >> mov;

                string res = c.cifrado(mov, palabra,true);

                cout<<string(20,'=')<<"\n";
                cout <<"\t"<<res<<"\n";
                cout<<string(20,'=')<<"\n";

                break;
            }
            case 2:{

                cout << "Ingrese cuantos movimientos desea: ";
                cin >> mov;
                c.cifradotxt(mov);



                break;
            }
            case 3:{

                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                cout << "Ingrese la palabra a decifrar: ";
                getline(cin, palabra);

                cout << "Ingrese cuantos movimientos son para decifrar: ";
                cin >> mov;

                string res = c.decifrado(mov,palabra,true);

                cout<<string(20,'=')<<"\n";
                cout <<"\t"<<res<<"\n";
                cout<<string(20,'=')<<"\n";


                break;
            }
            case 4:{
                cout << "Ingrese cuantos movimientos desea: ";
                cin >> mov;
                c.decifradotxt(mov);

                break;
            }
            case 5:{
                break;
            }
            }

            break;
        }
        case 2:{
            printXOR();
            cin>>op;
            XOR x;

            // opciones XOR
            switch (op) {
            case 1:{
                cout<<"Ingrese la palabra a cifrar"<<endl;
                string palabra,key;
                cin>>palabra;
                cout<<"Ingrese la llave de la palabra";
                cin>>key;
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
            case 2:{
                x.cifradotxt();



                break;
            }

            case 3:{
                string palabra;
                string key;
                int bloq;

                cout << "Ingrese el texto cifrado en decimal: ";
                cin >> palabra;

                cout << "Ingrese la llave: ";
                cin >> key;

                cout << "Ingrese el tamano de la matriz: ";
                cin >> bloq;

                if (key.empty() || bloq <= 0 ||
                    palabra.empty() || palabra.size() % 3 != 0) {
                    cout << "Datos invalidos\n";
                    break;
                }

                string convertido = x.bytes(palabra);

                if (convertido.empty() || convertido.size() > bloq * bloq) {
                    cout << "Texto cifrado invalido o matriz insuficiente\n";
                    break;
                }

                string res = x.decifrado(bloq, convertido, key);

                cout << "Texto descifrado: " << res << endl;

                break;
            }
            case 4:{
                x.decifradotxt();
                break;

            }

            }


        }
        }

    }while(op != 4);
}


void print(){
    cout<<string(20,'=')<<"\n";
    cout<<"CRIPTO MANAGER\n";
    cout<<"1. Cifrado Cesar\n";
    cout<<"2. Cifrado XOR\n";
    cout<<"3. Cifrado Vigenere\n";
    cout<<"4. Salir\n";
    cout<<string(20,'=')<<"\n";
    cout<<"Seleccione: ";

}

void printCeasar(){
    cout<<string(20,'=')<<"\n";
    cout<<"--CIFRADO CEASAR--\n";
    cout<<"1. Cifrar Texto\n";
    cout<<"2. Cifrar Archivo.txt\n";
    cout<<"3. Decifrar Texto\n";
    cout<<"4. Decifrar Archivo.txt\n";
    cout<<"5. Volver al Menu Principal\n";
    cout<<string(20,'=')<<"\n";
    cout<<"Seleccione: ";
}
void printXOR(){
    cout<<string(20,'=')<<"\n";
    cout<<"--CIFRADO XOR--\n";
    cout<<"1. Cifrar Texto\n";
    cout<<"2. Cifrar Archivo.txt\n";
    cout<<"3. Decifrar Texto\n";
    cout<<"4. Decifrar Archivo.txt\n";
    cout<<"5. Volver al Menu Principal\n";
    cout<<string(20,'=')<<"\n";
    cout<<"Seleccione: ";

}