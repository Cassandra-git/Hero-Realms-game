#ifndef MONTANTINVALIDE_HPP
#define  MONTANTINVALIDE_HPP
#include <exception>
#include <string>

class MontantInvalide : public std::exception {
private:
    std::string message;

public:
    MontantInvalide(const std::string& msg) : message(msg) {}

    // Redéfinition de la méthode what()
    const char* what() const noexcept override {
        return message.c_str();
    }
};

#endif