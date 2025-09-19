//Directive de précompilation qui évite une double inclusion du fichier de classe
#pragma once

//Inclusion de la librairie Arduinon pour pouvoir utiliser l'ensemble de fonctions
//Arduino Serial.println(), DDRL, PINK, pinMode(), etc.
#include <Arduino.h> 

class Personnage {
  private:
  //Liste des attributs de la classe
  //Le personnage
  int iVie;
  int iVieMax;
  int iMana;
  int iManaMax;
  int iEndurance;
  int iEnduranceMax;
  int iExp;
  int iExpNextLevel;
  int iValeurExp; 
  int iLevel;
  String sNom;
  
  //Arme du personnage
  String sNomArme;
  int iDegats;
  int iCoutEndurance;

  //Liste des méthodes de la classe
  public:  
  //Liste des constructeurs
  Personnage();
  Personnage(int iVie, int iMana, int iEndurance, String sNom);
  Personnage(int iVie, int iMana, int iEndurance, String sNom, String sNomArme, int iDegats, int iCoutEndurance);
  
  //Le destructeur
  //facultatif car aucune allocation dynamique et crée automatiquement par le compilateur 
  //si aucun destructeur n'est spécifié.
  ~Personnage(); 
  
  //Liste des accesseurs
  int getVie();
  void setVie(int iVie);
  int getVieMax();
  void setVieMax(int iVieMax);
  int getMana();
  int getManaMax();
  void setMana(int iMana);
  int getEndurance();
  int getEnduranceMax();
  void setEndurance(int iEndurance);
  int getExp();
  void setExp(int iExp);
  int getExpNextLevel();
  int getValeurExp();
  int getLevel();
  void setLevel(int iLevel);
  String getNom();
  void setNom(String sNom);
  String getNomArme();
  void setNomArme(String sNomArme);
  int getDegatArme();
  void setDegatArme(int iDegats);
  int getCoutEndurance();
  void setCoutEndurance(int iCoutEndurance);
  
  //Les méthodes
  void recevoirDegats(int iDegats);
  void attaquer(Personnage *cible);
  void boireEstus(int iVie);
  void changerArme(String sNomArme, int iDegats, int iCoutEndurance);
  void gainExp(int iExp);
  int isGainLevel();
  bool estVivant();
  void printStatsC();
  void printStats();
};

