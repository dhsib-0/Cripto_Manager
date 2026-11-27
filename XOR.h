#ifndef XOR_H
#define XOR_H
#include <iostream>


class XOR{
public:
    XOR();
   std::string cifrado(int mov, std::string palabra,std::string Key);
    std::string decifrado(int mov, std::string palabra,std::string Key);
    void cifradotxt(std::string Key);
    void decifradotxt(int mov, std::string palabra,std::string Key);
    std::string hexa(std::string palabra);
    std::string bytes(std::string);


};

#endif // XOR_H
