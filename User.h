#ifndef USER_H
#define USER_H
#include <iostream>
class user {
public:
    user(std::string u,std::string c);
    bool iniciar();
    void Reg();
    ~user();
    std::string ObtenerRol();
private:
    struct nodo{
        std::string usuario;
        std::string contra;
        nodo * sig;
        std::string rol;

    };
    std::string u;
    std::string c;
    std::string rolActual;
    nodo * inicio;

};

#endif // USER_H
