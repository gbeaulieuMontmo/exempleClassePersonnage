#include <Arduino.h>
#include <ClassePersonnage.h>

void setup() {
  Serial.begin(9600);
}

void loop() {
  //Test des 3 constructeurs
  Personnage test, test2(125, 30, 200, "Guillaume");

  Personnage test3(20, 10, 50, "Nain avec barbe", "Marteau en fer", 40, 20);
  //test.printStatsC();
  //test2.printStatsC();
  //test3.printStatsC();
  
  //Test de l'attaque -> cible vivante
  test2.attaquer(&test);
  test.printStats();
  (test.estVivant())?Serial.print(test.getNom() + " est vivant!"):Serial.print(test.getNom() + " est mort! :(");
  
  //Test du heal
  test.boireEstus(50);
  test.printStats();
  
  //Test changement d'arme
  test2.changerArme("Epee ultime", 100, 10);
  test2.printStatsC();
  
  //Test de l'attaque -> cible morte
  test2.attaquer(&test);  
  test.printStats();
  (test.estVivant())?Serial.print(test.getNom() + " est vivant!"):Serial.print(test.getNom() + " est mort! :(");
   
  test2.printStatsC();
  
  //Test level up
  test2.setExp(60);
  test2.printStatsC();
  while(1);
}
