#include "ClassePersonnage.h"
#include <Arduino.h> 

//***************************************************************
//Liste des constructeurs
//***************************************************************
// Constructeur par défaut
Personnage::Personnage()
{
  iVie = 10;
  iVieMax = 10;
  iMana = 20;
  iManaMax = 20;
  iEndurance = 100;
  iEnduranceMax = 100;
  iExp = 0;
  iLevel = 1;
  iExpNextLevel = (iLevel * 10) + 50;;
  iValeurExp = iLevel * 10;
  sNom = "James Doe";
  sNomArme = "Epee rouille";
  iDegats = 2; 
  iCoutEndurance = 20; 
}

// Constructeur avec les paramètres essentiels
Personnage::Personnage(int iVie, int iMana, int iEndurance, String sNom)
{
  this->iVie = iVie;
  iVieMax = iVie;
  this->iMana = iMana;
  iManaMax = iMana;
  this->iEndurance = iEndurance;
  iEnduranceMax = iEndurance;
  this->iExp = 0;
  this->iLevel = 1;
  iExpNextLevel = (iLevel * 10) + 50;;
  iValeurExp = iLevel * 10;
  this->sNom = sNom;
  this->sNomArme = "Epee rouille";
  this->iDegats = 2;   
  this->iCoutEndurance = 20;  
}

// Constructeur avec tous les paramètres
Personnage::Personnage(int iVie, int iMana, int iEndurance, String sNom, String sNomArme, int iDegats, int iCoutEndurance)
{
  this->iVie = iVie;
  iVieMax = iVie;
  this->iMana = iMana;
  iManaMax = iMana;
  this->iEndurance = iEndurance;
  iEnduranceMax = iEndurance;
  this->iExp = 0;
  this->iLevel = 1;
  iExpNextLevel = (iLevel * 10) + 50;
  iValeurExp = iLevel * 10;
  this->sNom = sNom;
  this->sNomArme = sNomArme;
  this->iDegats = iDegats;   
  this->iCoutEndurance = iCoutEndurance;   
}

//***************************************************************
//Le destructeur
//***************************************************************
Personnage::~Personnage()
{
  //facultatif car aucune allocation dynamique et crée automatiquement par le compilateur 
  //si aucun destructeur n'est spécifié.  
}

//***************************************************************
//Liste des accesseurs
//***************************************************************

// Accesseur de l'attribut iVie
int Personnage::getVie()
{
  return iVie;  
}

// Mutateur de l'attribut iVie
void Personnage::setVie(int iVie)
{
  this->iVie = iVie;  
}

// Accesseur de l'attribut iVieMax
int Personnage::getVieMax()
{
  return iVieMax;
}

// Mutateur de l'attribut iVieMax
void Personnage::setVieMax(int iVieMax)
{
  this->iVieMax = iVieMax;    
}

// Accesseur de l'attribut iMana
int Personnage::getMana()
{
  return iMana;  
}

// Accesseur de l'attribut iManaMax
int Personnage::getManaMax()
{
  return iManaMax;  
}

// Mutateur de l'attribut iMana
void Personnage::setMana(int iMana)
{
  this->iMana = iMana;  
}

// Accesseur de l'attribut iEndurance
int Personnage::getEndurance()
{
  return iEndurance;  
}

// Accesseur de l'attribut iEnduranceMax
int Personnage::getEnduranceMax()
{
  return iEnduranceMax;  
}

// Mutateur de l'attribut iEndurance
void Personnage::setEndurance(int iEndurance)
{
  this->iEndurance = iEndurance;  
}

// Accesseur de l'attribut iExp
int Personnage::getExp()
{
  return iExp;  
}

// Mutateur de l'attribut iExp
void Personnage::setExp(int iExp)
{
  this->iExp = iExp;  
  //Vérifier si gain de niveau  
  if(isGainLevel())
  {
    Serial.println("Level up!!");    
  }
}

// Accesseur de l'attribut iValeurExp
int Personnage::getValeurExp()
{
  return iValeurExp; 
}

// Accesseur de l'attribut iLevel
int Personnage::getLevel()
{
  return iLevel;  
}

// Mutateur de l'attribut iLevel
void Personnage::setLevel(int iLevel)
{
  this->iLevel = iLevel;
}

// Accesseur de l'attribut iExpNextLevel
int Personnage::getExpNextLevel()
{
  return iExpNextLevel;  
}

// Accesseur de l'attribut sNom
String Personnage::getNom()
{
  return sNom;
}

// Mutateur de l'attribut sNom
void Personnage::setNom(String sNom)
{
  this->sNom = sNom;  
}

// Accesseur de l'attribut sNomArme
String Personnage::getNomArme()
{
  return sNomArme;  
}

// Mutateur de l'attribut sNomArme
void Personnage::setNomArme(String sNomArme)
{
 this->sNomArme = sNomArme; 
}

// Accesseur de l'attribut iDegats
int Personnage::getDegatArme()
{
  return iDegats;  
}

// Mutateur de l'attribut iDegats
void Personnage::setDegatArme(int iDegats)
{
  this->iDegats = iDegats;
}

// Accesseur de l'attribut iCoutEndurance
int Personnage::getCoutEndurance()
{
  return iCoutEndurance;  
}

// Mutateur de l'attribut iCoutEndurance
void Personnage::setCoutEndurance(int iCoutEndurance)
{
  this->iCoutEndurance = iCoutEndurance;
}

//***************************************************************
//Liste des méthodes
//***************************************************************

// Le personnage reçoit des dégâts
void Personnage::recevoirDegats(int iDegats)
{
  iVie -= iDegats;

  if(iVie < 0) iVie = 0;
}

// Le personnage attaque une cible
void Personnage::attaquer(Personnage *cible)
{
  cible->recevoirDegats(this->iDegats);  
  
  //Si la cible est morte
  if(!cible->estVivant())
  {
    this->gainExp(cible->getValeurExp());
  }
}

// Le personnage boit une estus pour regagner de la vie
// Référence Dark Souls : https://darksouls.wiki.fextralife.com/Estus+Flask
void Personnage::boireEstus(int iVie)
{
  this->iVie += iVie;
  if(this->iVie > iVieMax) this->iVie = iVieMax;
}

// Change l'arme du personnage
void Personnage::changerArme(String sNomArme, int iDegats, int iCoutEndurance)
{
  this->sNomArme = sNomArme;
  this->iDegats = iDegats;
  this->iCoutEndurance = iCoutEndurance;  
}

// Ajoute de l'expérience au personnage
void Personnage::gainExp(int iExp)
{
  this->iExp += iExp;
  //Vérifier si gain de niveau  
  if(isGainLevel())
  {
    Serial.println("Level up!!");    
  }
}

// Vérifie si le personnage a gagné un niveau
int Personnage::isGainLevel()
{
  if(iExp >= iExpNextLevel)
  {
    iLevel++;
    iExpNextLevel = (iLevel * 10) + 50; 
    iExp = 0;
    iVieMax += 10;
    iVie = iVieMax;
    iManaMax += 5;
    iMana = iManaMax;
    iEnduranceMax += 20; 
    iEndurance = iEnduranceMax;
    return 1;
  }  
  return 0;
}

// Vérifie si le personnage est vivant
bool Personnage::estVivant()
{
  return iVie > 0;  
}

// Version complète pour l'affichage des stats
void Personnage::printStatsC()
{
  Serial.println();
  Serial.print("Statistique de ");
  Serial.println(sNom);
  Serial.println("----------------------------------");
  Serial.println("----------------------------------");
  Serial.print("Vie: ");
  Serial.print(iVie);
  //Serial.print(this->getVie()); //2ime façon d'écrire la ligne du dessus.
  Serial.print("/");
  Serial.println(iVieMax);
  Serial.print("Mana: ");
  Serial.print(iMana);
  Serial.print("/");
  Serial.println(iManaMax);
  Serial.print("Endurance: ");
  Serial.print(iEndurance);
  Serial.print("/");
  Serial.println(iEnduranceMax);
  Serial.print("Niveau: ");
  Serial.println(iLevel); 
  Serial.print("Experience: ");
  Serial.print(iExp); 
  Serial.print("/");
  Serial.println(iExpNextLevel);
  Serial.println();
  Serial.println("L'arme de " + sNom + " est " + sNomArme);
  Serial.print("Degats de l'arme: ");
  Serial.println(iDegats); 
  Serial.print("Cout endurance: ");
  Serial.println(iCoutEndurance); 
}

// Version simplifiée pour l'affichage des stats
void Personnage::printStats()
{
  Serial.println();
  Serial.println(sNom);
  Serial.print("Vie: ");
  Serial.print(iVie);
  Serial.print("/");
  Serial.println(iVieMax);

}
