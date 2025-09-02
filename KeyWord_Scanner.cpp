#include <iostream>
#include <sstream>
#include <fstream>
#include <vector>
using namespace std;

class clsFileScanner
{
    private:

    string _FileName;
    string _KeyWord;
    int _WordsCount;
    string _enWord;
    vector<int> _TotallinesNumber;
    short _algKind;
    int _Key = 0;


    bool WordsValidation(string Word)
    {

    if (Word == _KeyWord)
    {
        return true;
    }
    else if (Word.size() == _KeyWord.size())
    {
        int equality = 0;
        
        for(int i = 1; i < _KeyWord.size(); i++)
        {
            if(Word[i] == _KeyWord[i])
            {
                equality++;
            }
        }

        if (equality == (Word.size() - 1))
            {
                return true;      
            }

    }
    
    return false;  
    }


    void getKey()
    {
        cout << "Enter encryption key : ";
        cin >> _Key;
    }


    void XOR(string& word)
    {
    for(char& x : word)
    {
        x = x ^ _Key;
    }

    _enWord = word;

    }


    void Caesar_Cipher(string& word)
    {

    short i = 0;

    for(char x : word)
    {
        int num = (int)x;
        num += 3;
        word[i] = char(num);
        i++;
    }

    _enWord = word;

    }


    void getAlgKind()
    {
        
        cout << "What algorithm do you want to use to encrypt words? \n";
        cout << "XOR = 1   Caesar Cipher = 2 \n";
        cin >> _algKind;
        if(_algKind == 1)
        {
            getKey();
        }
    }

    void encryptWord(string& word)
    {

        if(_algKind == 1)
        {
            XOR(word);
        }
        else if (_algKind == 2)
        {
            Caesar_Cipher(word);
        }
        else
        {
            cout << "Wrong choise\n";
            getAlgKind();
        }

    }


    public:

    clsFileScanner()
    {
        _WordsCount = 0;
    }


    void GetInputs()
    {

    cout << "Enter the file name that you want to scan\n";
    cin >> _FileName;
    cout << "Enter the key word that you want to find\n";
    cin >> _KeyWord;
    cout << endl;

    }


    void ScanFile()
    {

    ifstream File(_FileName);
    string word;
    string line;
    int lineNumber = 0;

    if (File.is_open())
    {
        getAlgKind();
        while(getline(File,line))
        {
            lineNumber++;
            istringstream lToW(line);

            while (lToW >> word)
            {
                if(WordsValidation(word))
                {
                    _WordsCount++;
                    _TotallinesNumber.push_back(lineNumber);
                    encryptWord(word);
                }
            }
            
        }        
    }
    else
    {
        cout << "File is not exist\n";
    }

    }


    void FinalResults()
    {
    cout << "Key word : (" << _KeyWord << ")" << " repeated " << _WordsCount << " Time(s)\n";
    cout << "In lines : ";

    for(int i = 0; i < _TotallinesNumber.size(); i++)
    {
        cout << _TotallinesNumber[i] << " ";
    }
    cout << endl << endl;
    }


    void EditWord()
    {
        cout << "Key word [" << _KeyWord << "] after encryption is " << _enWord  << endl;
        cout << endl;
    }


};


int main()
{
    clsFileScanner File;
     
    File.GetInputs();
    File.ScanFile();
    File.FinalResults();
    File.EditWord();


    return 0;
}