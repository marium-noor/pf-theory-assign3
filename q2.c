#include <stdio.h>

int calculateFuel(int fuel, int consumption, int recharge, int solarBonus, int planet, int totalPlanets) {

 if (fuel <= 0) {
   printf("Fuel exhausted! Mission failed.\n");
   return 0;
  }
  if (planet > totalPlanets) {
   printf("Mission completed successfully!\n");
 return fuel;
}
 fuel -= consumption;
 if (planet % 4 == 0) fuel += recharge + solarBonus;
 printf("Planet: %d, Fuel remaining = %d\n", planet, fuel);
 return calculateFuel(fuel, consumption, recharge, solarBonus, planet + 1, totalPlanets);
}
int main() {
 int fuel = 1000, consumptionPerPlanet = 100, recharge = 30, solarBonus = 50, totalPlanets = 7;
 calculateFuel(fuel, consumptionPerPlanet, recharge, solarBonus, 1, totalPlanets);
 return 0;
}