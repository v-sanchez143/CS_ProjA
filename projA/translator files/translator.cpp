#include<iostream>
#include<fstream>
#include<string>
using namespace std;

/* INSTRUCTION:  Complete all ** parts.
   Copy functions in parser.cpp here.
   but the old main() function in parser.cpp should be removed.
*/

// --------- Scanner.cpp functions -------------------------
bool isVowel(char c); //true if c is a vowel(a e i o u I E)
bool isDWZJ(char c); //true if c is d/w/z/j ** note y not included because it have its own special rule (check notes) **
bool isBGKMPR(char c); //true if c is b/g/k/m/p/r ** note h & n not included because they have their own special rule (check notes) **
const int q0 = 0, qs = 1, qt = 2, qc = 3, q2 = 4, q3 = 5, q01f = 6, q03f = 7; //state names for easier reading (each num just distinct)
bool word(string s)
{
    int state = q0; //every word starts in start state (q0)
    int charpos = 0;
    /* replace the following todo the word dfa  ** */

    while (s[charpos] != '\0') //'\0' == end of string
    {
        char c = s[charpos]; //c == s[charpos] == the current letter (for easier read)

        //each if is one trs line: Trs(state, letter) = next state 
        //** only one can match b/c each letter is in exactly one group **

        // ** from q0 (start state) **
        if (state == q0 && isVowel(c)) //Trs(q0, V) = q01f
            state = q01f;

        else if (state == q0 && c == 's') //Trs(q0, s) = qs
            state = qs;

        else if (state == q0 && c == 't') //Trs(q0, t) = qt
            state = qt;

        else if (state == q0 && c == 'c') //Trs(q0, c) = qc
            state = qc;

        //HELPER FUNC bgkmpr and h and n 
        else if (state == q0 && (c == 'h' || c == 'n' || isBGKMPR(c))) //Trs(q0, bghkmpnr) = q3
            state = q3;

        //HELPER FUNC dwzj and y
        else if (state == q0 && (c == 'y' || isDWZJ(c))) //Trs(q0, dwzyj) = q2
            state = q2;


        // ** from single states **
        else if (state == qs && isVowel(c)) //Trs(qs, V) = q01f
            state = q01f;

        else if (state == qs && c == 'h') //Trs(qs, h) = q2  ** note h's "special rule" **
            state = q2;

        else if (state == qt && isVowel(c)) //Trs(qt, V) = q01f
            state = q01f;

        else if (state == qt && c == 's') //Trs(qt, s) = q2
            state = q2;

        else if (state == qc && c == 'h') //Trs(qc, h) = q2  ** note h's "special rule" **
            state = q2;

        else if (state == q2 && isVowel(c)) //Trs(q2, V) = q01f
            state = q01f;

        else if (state == q3 && isVowel(c)) //Trs(q3, V) = q01f
            state = q01f;

        else if (state == q3 && c == 'y') //Trs(q3, y) = q2 ** note y's "spcial rule" **
            state = q2;

        // ** from q01f FINAL **
        else if (state == q01f && isVowel(c)) //Trs(q01f, V) = q01f [loop back]
            state = q01f;

        else if (state == q01f && c == 'n') //Trs(q01f, n) = q03f ** note n's "special rule" **
            state = q03f;

        else if (state == q01f && c == 's') //Trs(q01f, s) = qs
            state = qs;

        else if (state == q01f && c == 't') //Trs(q01f, t) = qt
            state = qt;

        else if (state == q01f && c == 'c') //Trs(q01f, c) = qc
            state = qc;

        //HELPER FUNC dwzyj and y
        else if (state == q01f && (c == 'y' || isDWZJ(c))) //Trs(q01f, dwzyj) = q2
            state = q2;

        //HELPER FUNC bgkmpr and h
        else if (state == q01f && (c == 'h' || isBGKMPR(c))) //Trs(q01f, bghkmpr) = q3
            state = q3;


        // ** from q03f FINAL **
        else if (state == q03f && isVowel(c)) //Trs(q03f, V) = q01f 
            state = q01f;

        else if (state == q03f && c == 's') //Trs(q03f, s) = qs
            state = qs;

        else if (state == q03f && c == 't') //Trs(q03f, t) = qt
            state = qt;

        else if (state == q03f && c == 'c') //Trs(q03f, c) = qc
            state = qc;

        //HELPER FUNC dwzyj and y
        else if (state == q03f && (c == 'y' || isDWZJ(c))) //Trs(q03f, dwzyj) = q2
            state = q2;

        //HELPER FUNC bgkmpr and h and n 
        else if (state == q03f && (c == 'h' || c == 'n' || isBGKMPR(c))) //Trs(q03f, bghkmnpr) = q3
            state = q3;

        else
            return(false); //no trs matched -> not valid word

        charpos++; //move on to next letter

    }//end of while


  //in one of the final states
    if (state == q01f || state == q03f) return(true);  // end in a final state

    else return(false);

}
bool period(string s)
{
    if (s == ".") //if token is a period('.') -> return true
        return true;
    else //otherwise return false
        return false;
}
enum tokentype {
    ERROR, WORD1, WORD2, PERIOD, EOFM, VERB,
    VERBNEG, VERBPAST, VERBPASTNEG, IS, WAS, OBJECT, SUBJECT,
    DESTINATION, PRONOUN, CONNECTOR
};
string tokenName[30] = { "ERROR", "WORD1","WORD2","PERIOD",
  "EOFM","VERB","VERBNEG","VERBPAST","VERBPASTNEG","IS",
  "WAS","OBJECT","SUBJECT","DESTINATION","PRONOUN",
  "CONNECTOR" };
struct reservedWord
{
    string word; //the reserved word
    tokentype type; //its token type
};
const int NUMRESERVED = 18; //amt of words in the table
reservedWord reservedWords[NUMRESERVED] = {
    //verb markers
    {"masu",VERB},
    {"masen",VERBNEG},
    {"mashita",VERBPAST},
    {"masendeshita",VERBPASTNEG},
    { "desu",IS},
    { "deshita",WAS},

    //obj/subj/dest
    {"o",OBJECT},
    {"wa",SUBJECT},
    {"ni", DESTINATION},

    //pronouns
    {"watashi",PRONOUN},
    {"anata",PRONOUN},
    {"kare",PRONOUN},
    {"kanojo",PRONOUN},
    {"sore",PRONOUN},

    //connectors
    {"mata", CONNECTOR},
    {"soshite",CONNECTOR},
    {"shikashi",CONNECTOR},
  {"dakara",CONNECTOR}
};
void scanner(tokentype& tt, string& w) //tt & w are pbr(&) so the values set here are seen by main after function returns
{
    cin >> w; //read next word (skips blanks between words)

    // 1. If it is eofm, return right now.   
    if (w == "eofm")
    {
        tt = EOFM;
        return;
    }

    // 2. Call the token functions (word and period) one after another (if-then-else).
    // Generate a lexical error message if both DFAs failed.
    // Let the tokentype be ERROR in that case.
    if (word(w)) //the word DFA accepted it
    {
        // 3. If it was a word, check against the reservedwords list.
        // If not reserved, tokentype is WORD1 or WORD2 decided based on the last character.

        for (int i = 0; i < NUMRESERVED; i++) //look at each reserved word
            if (w == reservedWords[i].word) //found a match
            {
                tt = reservedWords[i].type; //use its token type
                return; //done w this word
            }

        //not reserved: WORD2 if it ends w I or E 
        char last = w[w.length() - 1]; //last letter of word
        if (last == 'I' || last == 'E')
            tt = WORD2;

        else //othherwise WORD1
            tt = WORD1;
    }

    else if (period(w)) //the period DFA accepted it
        tt = PERIOD;

    else
    {
        //both DFAs failed -> lexical error
        cout << "LEXICAL ERROR: invalid token " << w << endl;
        tt = ERROR;
    }

    // 4. Return the token type & string  (pass by reference)

}//the end of scanner

//end of scanner.cpp functions
 
// ----- Changes to the parser.cpp content ---------------------

// ** Comment update: Be sure to put the corresponding grammar 
//    rule with translator rules above each non-terminal function.

// ** Remove the print() statements in each non-terminal function and match().

// ** Each non-terminal function should return the translated English string.

// --------- Parser.cpp functions -------------------------

// ----- Four Utility Functions and Globals -----------------------------------

//Globals shared by the 2 functions(next_token and match)
//Purpose: Tokens will be stored in globals so they are not lost between functions
tokentype saved_token; //holds the tonken's type
string saved_lexeme; //holds the word itself
bool token_available = false; //true = we have a token that hasn't been matched yet
// ** Need syntaxerror1 and syntaxerror2 functions (each takes 2 args)
//    to display syntax error messages as specified by me.  

// Type of error: match fail, incorrect token type found
// Done by: Manya Sanchez
// Args/Params:
// lexeme == the (string) word that was found from saved_lexeme (read by scanner), 
// expected == the token type the grammar needed from match()
void syntaxerror1(string lexeme, tokentype expected)
{
    cout << "SYNTAX ERROR: expected " << tokenName[expected] << " but found " << lexeme << endl;
    exit(1); //halt
}

// Type of error: default case in switch stmt picked meaning invalid or unexpected token inputed
// Done by: Manya Sanchez
// Args/Params:
// lexeme == the (string) word that didnt fit from saved_lexeme()
// parser_function == the (string) name of grammar function that couldnt continue 
void syntaxerror2(string lexeme, string parser_function)
{
    cout << "SYNTAX ERROR: unexpected " << saved_lexeme << " found in " << parser_function << endl;
    exit(1); //halt
}

// ** Need the updated match and next_token with 2 global vars
// saved_token and saved_lexeme

// Purpose: 
//      -> look at the next token w/o using it up
//      -> calls scanner only if the last token was already matched so 
//      calling next_token() multiple times in a row returns the same token
// Done by: R-Gee Capili
tokentype next_token()
{
    if (!token_available) //no unused token waiting
    {
        scanner(saved_token, saved_lexeme); //read next word from the input
        token_available = true; //now one waiting
    }

    return saved_token; //return token type
} //end of next_token

// Purpose: check if next token is the expected type
//          if yes -> print statement and use token up so the next
//          call to next_token() reads a new word
//          if no -> syntax error
// Done by: R-Gee Capili
bool match(tokentype expected)
{
    if (next_token() != expected) //wrong/not matching token type
    {
        syntaxerror1(saved_lexeme, expected); //print error and halt
        return false;
    }

    //Otherwise token matches
    else
    {
        token_available = false; //token used up
        return true;
    }
} //end of match



//=================================================
// File translator.cpp written by Group Number: 7
//=================================================

// ----- Additions to the parser.cpp ---------------------

// ** Declare Lexicon (i.e. dictionary) that will hold the content of lexicon.txt
// Make sure it is easy and fast to look up the translation.
// Do not change the format or content of lexicon.txt 
//  Done by: Rgee Capili

// ** structuring the lexicon similar to reservedwords table [from scanner]
// ** Do not require any file input for this. Hard code the table.
struct lexiconEntry
{
    string japanese; //japanese word
    string english; //englilsh word translation
};

const int LEXICONSIZE = 48; //amt of words in the (lexicon) dictionary
lexiconEntry lexicon[LEXICONSIZE] =
{
    //{japanese, english}
    {"watashi", "I/me"},
    {"anata", "you"},
    { "kare", "he/him" },
    { "kanojo", "she/her" },
    { "sore", "it" },
    { "mata", "Also" },
    { "soshite", "Then" },
    { "shikashi", "However" },
    { "dakara", "Therefore" },
    { "daigaku", "college" },
    { "kurasu", "class" },
    { "hon", "book" },
    { "tesuto", "test" },
    { "ie", "home" },
    { "isu", "chair" },
    { "seito", "student" },
    { "sensei", "teacher" },
    { "tomodachi", "friend" },
    { "jidoosha", "car" },
    { "gyuunyuu", "milk" },
    { "biiru", "beer" },
    { "choucho", "butterfly" },
    { "ryouri", "cooking" },
    { "toire", "restroom" },
    { "gohan", "meal" },
    { "okane", "money" },

    { "yasashii", "easy" },
    { "muzukashii", "difficult" },
    { "ureshii", "pleased" },
    { "shiawase", "happy" },
    { "kanashii", "sad" },
    { "omoi", "heavy" },
    { "oishii", "delicious" },
    { "tennen", "natural" },

    { "nakI", "cry" },
    { "ikI", "go" },
    { "tabE", "eat" },
    { "ukE", "take" },
    { "kakI", "write" },
    { "yomI", "read" },
    { "nomI", "drink" },
    { "agE", "give" },
    { "moraI", "receive" },
    { "butsI", "hit" },
    { "kerI", "kick" },
    { "shaberI", "talk" },
    { "yarI", "do" },
    { "yorokobI", "enjoy" }
};

// ** Additions to parser.cpp here:
//    getEword() - using the current saved_lexeme, look up the English word
//                 in Lexicon. If it is there return the English word, otherwise return the original lexeme
//  Done by: Rgee capili
string getEword(string jword)
{
    for (int i = 0; i < LEXICONSIZE; i++) //look at each dictionary word
    {
        if (jword == lexicon[i].japanese) //if found a match
            return lexicon[i].english; //return the english translation
    }

        //otherwise the loop checked every word and no match found so its not in the dictionary 
        return jword; //return the japanese word
}


// ----- RDP functions - one per non-term -------------------

// ** Make each non-terminal into a function here
// ** Be sure to put the corresponding grammar rule above each function
// ** Be sure to put the name of the programmer above each function

//[parser.cpp] void -> [translator.cpp] string
//prototypes for RDP functions:
string story();
string story_prime();
string sentence();
string after_subject();
string after_noun();
string after_object();
string connector();
string noun();
string verb();
string tense();
string be();

// Grammar: <story> -> <sentence> <story_prime>
// Translation: T(<story>) = T(<sentence>) + '\n' + T(<story_prime>)
// Done by: manya sanchez & rgee capili
string story()
{
    string s1 = sentence(); //translation of 1st sentence [every story has a sentence minimum]
    string s2 = story_prime(); //translation of the rest 
    //whether there's another sentence or not [epsilon] 
    return s1 + '\n' + s2;
} //end of story

// Grammar: <story_prime> -> <sentence> <story_prime> | epsilon
// Done by: manya sanchez & rgee capili
//recursion "is there another sentence or done?"
// Translation: T(<story_prime>) = (sentence) + '\n' + T(<story_prime>)
// = "" (epsilon)
string story_prime()
{
    switch (next_token()) //sentence can only start with cases (token types): CONNECTOR or WORD1 or PRONOUN
    {
    case CONNECTOR:
    case WORD1:
    case PRONOUN:
    {
        string s1 = sentence(); //translate the sentence
        string s2 = story_prime(); //recursively call it to translate the rest
        return s1 + '\n' + s2;
    }
    default: //eofm / epsilon
        return ""; //return blank
    }

} //end of story_prime

// Grammar: <sentence> -> <connector> <noun> SUBJECT <afterSUBJECT>
// Translation: T(<sentence>) = T(<connector>) + T(<noun>) + T(<after_subject>)
// Done by: manya sanchez & rgee capili
string sentence()
{
    string c = connector();
    string n = noun(); //the subject of sentence 'wa'
    match(SUBJECT); //call match to check [SUBJECT is a terminal from the scanner]
    string as = after_subject(); //the rest after the subject
    return c + n + as;
} //end of sentence

// Grammar: <after_subject> -> <verb> <tense> PERIOD
//             | <noun> <afterNOUN>
// Translation: T(<after_subject>) = T(<verb>) + T(<tense>)
// = T(<after_noun>) + T(<noun>')
// Done by: manya sanchez & rgee capili
string after_subject()
{
    switch (next_token())
    {
    case WORD2:   //<verb> starts w/ WORD2
        {  
        string v = verb();
        string t = tense();
        match(PERIOD); //call match to check [PERIOD is a terminal from the scanner]
        return v + t;
        //<noun> starts either w/ WORD1 or PRONOUN      
        }
    case WORD1:
        {}
    case PRONOUN:
    {
        string n1 = noun();
        string an = after_noun(); //translate the rest of sentence
        return an + n1;
    }

    default: //syntax error bc it should be a noun or verb token type
        //error func expects a string for the second parameter
        //so the function is sent as a string
        syntaxerror2(saved_lexeme, "after_subject");

    }

    return ""; //return blank
} //end of after_subject

// Grammar: <after_noun> -> <be> PERIOD | DESTINATION <verb> <tense> 
//                PERIOD | OBJECT <after_object>
// Translation: T(<after_noun>)
// = T(<be>)
// = T(<verb>) + T(<tense>) + "to "
// = T(<after_object>)
// Done by: Manya Sanchez & rgee capili
string after_noun()
{
    switch (next_token())
    {
        //<be> starts either w/ IS or WAS
    case IS:
    case WAS:
    {
        string b = be();
        match(PERIOD); //call match to check [PERIOD is a terminal from the scanner]
        return b;
    }

    case DESTINATION:
    {
        match(DESTINATION); //call match to check [DESTINATION is a terminal from the scanner]
        string v = verb();
        string t = tense();
        match(PERIOD); //call match to check [PERIOD is a terminal from the scanner]
        return v + t + "to ";
    }

    case OBJECT:
        match(OBJECT); //call match to check [OBJECT is a terminal from the scanner]
        return after_object();
        
        //none match -> syntax error
    default:
        syntaxerror2(saved_lexeme, "after_noun"); //print error and halt
    }

    return ""; //return blank
} //end of after_noun

// Grammar: <after_object> -> <verb> <tense> PERIOD | <noun> DESTINATION <verb> <tense> PERIOD
// Translation: T(<after_object>)
// = T(<verb>) + T(<tense>)
// = T(<after_object>) = T(<verb>) + T(<tense>) + "to " + T(<noun>'')
// Done by: Manya Sanchez & rgee capili
string after_object()
{
    switch (next_token())
    {
    case WORD2: //<verb> starts w/ WORD2
    {
        string v = verb();
        string t = tense();
        match(PERIOD); //call match to check [PERIOD is a terminal from the scanner]
        return v + t;
    }

        //<noun> starts either w/ WORD1 or PRONOUN
    case WORD1:
    case PRONOUN:
    {
        string n2 =noun();
        match(DESTINATION); //call match to check [DESTINATION is a terminal from the scanner]
        string v = verb();
        string t = tense();
        match(PERIOD); //call match to check [PERIOD is a terminal from the scanner]
        return v + t + "to " + n2;
    }

    default:    //syntax error: should be verb or noun token type
        syntaxerror2(saved_lexeme, "after_object");
    }

    return ""; //return blank

} //end of after_object

//translations involve getEword
// Grammar: <connector> -> CONNECTOR |epsilon
// Translation: T(<connector>)
// = getEword(saved_lexeme) + ' '
// = ""
// Done by: Manya Sanchez & rgee capili
string connector()
{
    switch (next_token())
    {
    case CONNECTOR:
        match(CONNECTOR); //call match to check [CONNECTOR is a terminal from the scanner]
        return getEword(saved_lexeme) + ' ';
        //no connector: eofm / epsilon
    default:
        break;
    }
    return "";
} //end of connector

// Grammar: <noun> -> WORD1 | PRONOUN
// Translation: T(<noun>) = getEword(saved_lexeme) + ' '
// Done by: Manya Sanchez & rgee capili
string noun()
{
    switch (next_token())
    {
    case WORD1:
        match(WORD1); //call match to check [WORD1 is a terminal from the scanner]
         return getEword(saved_lexeme) + ' ';
    case PRONOUN:
        match(PRONOUN); //call match to check [PRONOUN is a terminal from the scanner]
         return getEword(saved_lexeme) + ' ';
    default:    //syntax error bc it should be word1 | pronoun token type
        syntaxerror2(saved_lexeme, "noun");
    }
    return "";
} //end of noun

// Grammar: <verb> -> WORD2
// Translation: T(<verb>) = getEword(saved_lexeme) + ' '
// Done by: Manya Sanchez & rgee capili
string verb()
{
    match(WORD2); //only one possible choice so match directky
     return getEword(saved_lexeme) + ' ';

} //end of verb

//translations do not involve getEword
// Grammar: <tense> -> VERBPAST | VERBPASTNEG | VERB | VERBNEG
// Translation: T(<tense>) = "VERBPAST " | "VERBPASTNEG " | "VERB " | "VERBNEG "
// Done by: Manya Sanchez & rgee capili
string tense()
{
    switch (next_token()) {
    case VERBPAST:
        match(VERBPAST); //match to check[VERBPAST is a terminal from the scanner]
        return "VERBPAST";
    case VERBPASTNEG:
        match(VERBPASTNEG); //match to check[VERBPASTNEG is a terminal from the scanner]
        return "VERBPASTNEG";
    case VERB:
        match(VERB); //match to check[VERB is a terminal from the scanner]
        return "VERB";
    case VERBNEG:
        match(VERBNEG); //match to check[VERBNEG is a terminal from the scanner]
        return "VERBPASTNEG";
    default:    //syntax error bc it should be one of the 4 tense token types
        syntaxerror2(saved_lexeme, "tense");
    }
    return "";
} //end of tense

// Grammar: <be> -> IS | WAS 
// Translation: T(<be>) = "IS " | "WAS "
// Done by: Manya Sanchez & rgee capili
string be()
{
    switch (next_token())
    {
    case IS:
        match(IS); //call match to check[IS is a terminal from the scanner]
        return "IS";
    case WAS:
        match(WAS); //call match to check [PERIOD is a terminal from the scanner]
        return "WAS";
    default:
        syntaxerror2(saved_lexeme, "be");
    }
    return "";
} //end of be

//end of parser.cpp functions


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


//---------- HELPER FUNCTIONS from scanner.cpp--------------------

//true if c is a vowel(a e i o u I E)
bool isVowel(char c) //replaces the V in the DFA trs
{
    return(c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u' || c == 'I' || c == 'E');
}

//true if c is d/w/z/j ** note y not included because it have its own special rule (check notes) **
bool isDWZJ(char c)
{
    return(c == 'd' || c == 'w' || c == 'z' || c == 'j');
}

//true if c is b/g/k/m/p/r ** note h & n not included because they have their own special rule (check notes) **
bool isBGKMPR(char c)
{
    return(c == 'b' || c == 'g' || c == 'k' || c == 'm' || c == 'p' || c == 'r');
}