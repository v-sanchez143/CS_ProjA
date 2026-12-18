#include<iostream>
#include<fstream>
#include<string>
using namespace std;

/* INSTRUCTION:  Complete all ** parts.
   Copy functions in parser.cpp here.
   but the old main() function in parser.cpp should be removed.
*/

//=================================================
// File translator.cpp written by Group Number: 7
//=================================================

// ----- Additions to the parser.cpp ---------------------

// ** Declare Lexicon (i.e. dictionary) that will hold the content of lexicon.txt
// Make sure it is easy and fast to look up the translation.
// Do not change the format or content of lexicon.txt 
//  Done by: ** 


// ** Additions to parser.cpp here:
//    getEword() - using the current saved_lexeme, look up the English word
//                 in Lexicon. If it is there return the English word, otherwise return the original lexeme
//  Done by: ** 

// ----- Changes to the parser.cpp content ---------------------

// ** Comment update: Be sure to put the corresponding grammar 
//    rule with translator rules above each non-terminal function.

// ** Remove the print() statements in each non-terminal function and match().

// ** Each non-terminal function should return the translated English string.


//----------- Driver ---------------------------

// The new test driver to start the translator
// You don't need to change this part of the code.
int main()
{
  string s = story();
  cout << s;
  return 0;
}// end
//** require no other input files!


