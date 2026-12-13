#pragma once
#include <string>
class Mot
{
  private:
    std::string motSecret, motCache;

  public:
    Mot(const std::string &secret = "CHAT");
    const std::string &afficherMotCache() const;
    bool verifierLettre(char lettre);
    bool verifierMotComplet(const std::string &proposition) const;
    char revelerLettre();
    bool resteOccurrenceCachee(char lettre) const;
    bool estTrouve() const;
    const std::string &solution() const;
    bool operator==(const Mot &autre) const;
};
