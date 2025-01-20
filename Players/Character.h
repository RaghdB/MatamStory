#pragma once
#include <string>

class Character {
public:
    virtual std::string getCharacterName() const;

    virtual ~Character() = default;
};

class Responsible : public Character {
public:
    std::string getCharacterName() const override;
};

class RiskTaking : public Character {
public:
    std::string getCharacterName() const override;
};
