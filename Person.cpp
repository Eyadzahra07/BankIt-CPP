/*
 * Team Members:
 * 1. Team member 1
 * 2. Team member 2
 * 3. Eyad Mohamed Zahra  - Team member 3
 * 4.Team member 4
 * 5. Team member 5
 */
#include "Person.h"

// Initialize Static Variable
int Person::totalPersons = 0;

// Default Constructor
Person::Person()
{
    name = "";
    city = "";
    personId = 0;
    totalPersons++;
}

// Parameterized Constructor
 Person::Person(string n, string c, int i)
 {
     name = n;
     city = c;
     personId = i;
     totalPersons++;
 }
  // Virtual Destructor
  Person::~Person()
  {

  }
  //setters
  void Person::setName(string n)
  {
      name = n;
  }
  void Person::setCity(string c)
  {
      city = c;
  }
  void Person::setId(int i)
  {
      personId = i;
  }
  // Getters
  string Person::getName() const
  {
   return name;
  }
  string Person::getCity() const
  {
      return city;
  }
  int Person::getId() const
  {
      return personId;
  }
 void Person::displayInfo() const
{
    cout<<"person id is"<<getId()<<endl;
    cout<<"person city is "<<getCity()<<endl;
    cout<<"the person name is"<<getName()<<endl;
}
// Static Getter
int Person::getTotalPersons()
{
    return totalPersons;
}





