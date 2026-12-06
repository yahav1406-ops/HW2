
#include "Pirate.h"

//default bounty wasn't specified, we will assume it's zero
Pirate::Pirate() : name(""), bounty(0) {}

Pirate::Pirate(const string& name, int bounty) : name(name), bounty(bounty) {}

void Pirate::setName(const string& name){
    this->name = name;
}


std::string Pirate::getName(){
    return name;
}


std::ostream &operator<<(std::ostream &os, const Pirate &pirate){
    os << pirate.name << ", Bounty: " << pirate.bounty;
    return os;
}

int Pirate::getBounty() {
    return bounty;
}

void Pirate::setBounty(int bounty) {
    this->bounty = bounty;
}


