#ifndef VIGENERE_H
#define VIGENERE_H
#include <iostream>

class Vig{
public:
    std::string cifrado(std::string palabra,std::string Key);
    std::string decifrado(std::string palabra,std::string Key);
    void cifradotxt();
    void decifradotxt();


};


#endif // VIGENERE_H
