/*
 * Team Members:
 * 1. Team member 1
 * 2. Team member 2
 * 3. Eyad Mohamed Zahra  - Team member 3
 * 4.Team member 4
 * 5. Team member 5
 */

#ifndef PERSON_H_INCLUDED
#define PERSON_H_INCLUDED

#include <iostream>
#include <string>
#include "Enums.h"
using namespace std;

class Person
{
protected:
   string name;
   string city;
   int personId;
   static int totalPersons;

   public:
       // Default Constructor
       Person();

      // Parameterized Constructor
       Person(string n, string c, int i);

        // Virtual Destructor
        virtual ~Person();

         // Pure Virtual Functions
        virtual void displayInfo() const = 0;
        virtual string getRole() const = 0;

         //setters
         void setName(string n);
         void setCity(string c);
         void setId(int i);

        // Getters
        string getName() const;
        string getCity() const;
        int getId() const;

        // Static Getter
         static int getTotalPersons();

};


#endif // PERSON_H_INCLUDED
