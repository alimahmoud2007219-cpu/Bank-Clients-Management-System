#include <iostream>
#include <iomanip>
#include <fstream>
#include <vector>
#include <string>
#include <cstdlib>
using namespace std ;

const string FileName = "Data Clients.txt" ; 

void StartProject() ;

bool ClientExist ( string AccountNumber , string NewFile ) ; // Defnition of function

struct DataClient 
{
string AccountNumber ;
string PinCode ;
string Phone ;
string Name ;
double AccountBalance ;

bool MarkClient = false ;
} ;

DataClient ConvertLineToRecord ( string Line ) ; // Defnition of function

string ReadAccountNumber ( string message )
{
string Text ;
cout << endl << message ;
getline ( cin , Text ) ;

return Text ;
}

DataClient ReadNewClientDataToAdd ()
{
DataClient Data ;

cout << endl << endl << "Enter Account Number : " ;
getline ( cin >> ws , ( Data.AccountNumber ) ) ;

while ( ( ClientExist ( Data.AccountNumber , FileName  ) ) )
{
cout << endl << "There is Client already exist has this Account Number : ( " << Data.AccountNumber << " ) " ;
cout << endl << "Enter another Account Number : " ;

getline ( cin >> ws , ( Data.AccountNumber ) ) ;
} 

cout << endl << "Enter PinCode : " ;                 
getline ( cin , ( Data.PinCode ) ) ;

cout << endl << "Enter Phone : " ;
getline ( cin , ( Data.Phone ) ) ;

cout << endl << "Enter Name : " ;
getline ( cin , ( Data.Name ) ) ;

cout << endl << "Enter Account Balance : " ;
cin >> Data.AccountBalance ;


return Data ;
}

bool ClientExist ( string AccountNumber , string NewFile )
{
fstream File ;
File.open ( NewFile , ios::in ) ;

string Line ;
DataClient Data ;

if ( File.is_open() )
{

while ( getline ( File , Line ) )
{

if ( Line == "" )
continue ;

Data = ConvertLineToRecord ( Line ) ;

if ( AccountNumber == Data.AccountNumber )
{
File.close() ;

return true ;
}

}
}

File.close() ;

return false ;
}

DataClient ReadNewClientDataToUpdate ()
{
DataClient Data ;

cout << endl << "Enter PinCode : " ;                 
getline ( cin >> ws , ( Data.PinCode ) ) ;

cout << endl << "Enter Phone : " ;
getline ( cin , ( Data.Phone ) ) ;

cout << endl << "Enter Name : " ;
getline ( cin , ( Data.Name ) ) ;

cout << endl << "Enter Account Balance : " ;
cin >> ( Data.AccountBalance ) ;

return Data ;
}

vector <string> SplitWords ( string Text , string delim = "#//#" )
{
vector <string> GroupWords ;
string sWord ;
short Position = 0 ;

while ( ( Position = Text.find(delim) ) != std::string::npos )
{
sWord = Text.substr ( 0 , Position ) ;

if ( sWord != "" )
{
GroupWords.push_back(sWord) ;
}

Text.erase ( 0 , Position + delim.length() ) ;
}

if ( Text != "" )
{
GroupWords.push_back ( Text ) ;    
}

return GroupWords ;
}

string ConvertRecordToLine ( DataClient Data , string seperator = "#//#" )
{
string statement ;

statement += ( Data.AccountNumber + seperator ) ;
statement += ( Data.PinCode + seperator ) ;
statement += ( Data.Phone + seperator ) ;
statement += ( Data.Name + seperator ) ;
statement += to_string ( Data.AccountBalance ) ;

return statement ;
}

DataClient ConvertLineToRecord ( string Line )
{
DataClient Data ;

vector <string> GroupWords ;
GroupWords = SplitWords ( Line ) ;

Data.AccountNumber  = GroupWords.at(0) ;
Data.PinCode        = GroupWords.at(1) ;
Data.Phone          = GroupWords.at(2) ;
Data.Name           = GroupWords.at(3) ;
Data.AccountBalance = stod ( GroupWords.at(4) ) ;

return Data ;
}

vector <DataClient> SaveFileInVector ( string DataFile )
{
vector <DataClient> vClients ;
fstream File ;
File.open ( DataFile , ios::in ) ;

string Line ;
DataClient Data ;

if ( File.is_open() )
{

while ( getline ( File , Line ) )
{

if ( Line == "" )
{
continue ; 
}

Data = ConvertLineToRecord ( Line ) ;

vClients.push_back ( Data ) ;
}

File.close() ;
}

return vClients ;
}

vector <DataClient> SaveVectorInFile ( string DataFile , vector <DataClient> vClients )
{
fstream File ;
File.open ( DataFile , ios::out ) ;

string Line ;

if ( File.is_open() )
{

for ( DataClient C : vClients )    
{

if ( C.MarkClient == false )
{
Line = ConvertRecordToLine ( C ) ;

File << Line << endl ;
}

}

File.close() ;
}

return vClients ;
}

void AddLineDataToFile ( string DataFile , string Line )
{
fstream File ;
File.open ( DataFile , ios::out | ios::app ) ;

if ( File.is_open() )
{
File << Line << endl ;

File.close() ;
}

}

bool FindAccountNumber ( string AccountNumber , vector <DataClient> vClients , DataClient& cClient )
{

for ( DataClient C : vClients )
{

if ( C.AccountNumber == AccountNumber )
{
cClient = C ;

return true ;
}
}

return false ;
}

bool MarkClient ( string AccountNumber , vector <DataClient>& vClients )
{

for ( DataClient& C : vClients )
{
if ( C.AccountNumber == AccountNumber )
{
C.MarkClient = true ;

return true ;
}
}

return false ;
}

void PrintClientData ( DataClient Data )
{

cout << endl << "======================================================================" ;

cout << endl << "Account Number : "  << Data.AccountNumber ;
cout << endl << "PinCode : "         << Data.PinCode ;
cout << endl << "Phone : "           << Data.Phone ;
cout << endl << "Name : "            << Data.Name ;
cout << endl << "Account Balance : " << Data.AccountBalance ;

cout << endl << "======================================================================" ;

}

void PrintRecord ( DataClient Data )
{

cout << "|" << setw (15) << left << Data.AccountNumber ;
cout << "|" << setw (10) << left << Data.PinCode ;
cout << "|" << setw (12) << left << Data.Phone ;
cout << "|" << setw (30) << left << Data.Name ;
cout << "|" << setw (12) << left << Data.AccountBalance ;

}

void PrintAllClientsData ( vector <DataClient> vClients )
{

cout << "\n\n\t\t\t\t Clients List ( " << vClients.size() << " ) Client(s) " ;

cout << "\n____________________________________________________________________________________________________________________\n" ;

cout << "|" << setw (15) << left << "Account Number" ;
cout << "|" << setw (10) << left << "PinCode" ;
cout << "|" << setw (12) << left << "Phone" ;
cout << "|" << setw (30) << left << "Name" ;
cout << "|" << setw (12) << left << "Account Balance" ;

cout << "\n____________________________________________________________________________________________________________________\n" ;

for ( DataClient C : vClients )
{
PrintRecord ( C ) ;

cout << endl ;
}

cout << "____________________________________________________________________________________________________________________\n" ;

}


void AddClient()
{
DataClient NewClient ;
string NewLine ;

NewClient = ReadNewClientDataToAdd () ;
NewLine   = ConvertRecordToLine ( NewClient ) ;

AddLineDataToFile ( FileName , NewLine ) ;

}

void AddClients ()
{
char ReEnter = 'n' ;

do{    
cout << endl << "Add New Client Information :- " ;
AddClient () ;

cout << endl << "\n Do You Want To Add New Clients : " ;
cout << endl << "Enter [ Yes(y) / No(n) ] : " ;
cin  >> ReEnter ;
cin.ignore ( 1 , '\n' ) ;

} while ( ReEnter == 'y' || ReEnter == 'Y' ) ;

cout << endl << "New Clients Data Be Added Successfully !! " ;

}


void DeleteClient2 ( string AccountNumber , vector <DataClient>& vClients )
{

char ReEnter = 'n' ;
DataClient Data ;

if ( FindAccountNumber ( AccountNumber , vClients , Data ) )
{
PrintClientData ( Data ) ;

cout << endl << "Are you sure from delete data of this client ? " ;
cout << endl << "Enter [ Yes(y) / No(n) ] : " ;
cin  >> ReEnter ;
cin.ignore ( 1 , '\n' ) ;

if ( ReEnter == 'y' || ReEnter == 'Y' ) 
{
MarkClient ( AccountNumber , vClients ) ;

SaveVectorInFile ( FileName , vClients ) ;

cout << endl << "Client Data Deleted Sucessfully !!" ;

}

else 
{
cout << endl << "You Can delete Client's Data at any Time !!" ;

}

}

else 
{
cout << endl << "The Account Number That You Enterd ( " << AccountNumber << " ) is wrong !! " ;

}

}

void UpdateClient2 ( string AccountNumber , vector <DataClient>& vClients ) 
{

char ReEnter = 'n' ;
DataClient Data ;

if ( FindAccountNumber ( AccountNumber , vClients , Data ) )
{
PrintClientData ( Data ) ;

cout << endl << "Are you sure from update data of this client ? " ;
cout << endl << "Enter [ Yes(y) / No(n) ] : " ;
cin  >> ReEnter ;
cin.ignore ( 1 , '\n' ) ;

if ( ReEnter == 'y' || ReEnter == 'Y' ) 
{

for ( DataClient& C : vClients )    
{
if ( C.AccountNumber == AccountNumber )
{
C = ReadNewClientDataToUpdate() ;
C.AccountNumber = AccountNumber ;
}

}

SaveVectorInFile ( FileName , vClients ) ;

// vClients = SaveFileInVector ( FileName ) ;

cout << endl << "Client Data Updated Sucessfully !!" ;

}

else 
{
cout << endl << "You Can Update Client's Data at any Time !!" ;

}

}

else 
{
cout << endl << "The Account Number That You Enterd ( " << AccountNumber << " ) is wrong !! " ;

}

}

void FindClient2 ( string AccountNumber , vector <DataClient> vClients ) 
{
DataClient Data ;

if ( FindAccountNumber ( AccountNumber , vClients , Data ) )  
{
cout << endl << "Data of Account that you look for is :- " ;
PrintClientData ( Data ) ;

}

else 
{
cout << endl << "The Account Number That You Entered ( " << AccountNumber << " ) is wrong !! " ;

}

}


void AddMoneyInAccount ( string AccountNumber , vector <DataClient> &vClients )
{

double Money ;
cout << endl << "Enter the money you will add : " ;
cin  >> Money ;

for ( DataClient& C : vClients )
{
if ( C.AccountNumber == AccountNumber )
{
C.AccountBalance += Money ; 

cout << endl << "Done Successfully , New Balance is : " << C.AccountBalance ; 
}

}

}

void Deposit2 ()
{
DataClient Data ;
vector <DataClient> vClients ;
vClients = SaveFileInVector( FileName ) ;

string AccountNumber ;
cout << endl << endl << "Enter Account Number : " ;
getline ( cin >> ws , AccountNumber ) ;

while ( !( FindAccountNumber ( AccountNumber , vClients , Data ) ) )
{
cout << endl << "There is not Client exist has this Account Number : ( " << AccountNumber << " ) " ;
cout << endl << "Enter another Account Number : " ;

getline ( cin >> ws , AccountNumber ) ;
}
PrintClientData ( Data ) ;

AddMoneyInAccount ( AccountNumber , vClients ) ;

SaveVectorInFile ( FileName , vClients ) ;

}


void SubMoneyFromAccount ( string AccountNumber , vector <DataClient>& vClients , DataClient Data )
{
double Money ;
cout << endl << "Enter the money you will withdraw : " ;
cin  >> Money ;

while ( Money > Data.AccountBalance )
{
cout << endl << "Amounts exceeds the balance , you can withdraw up to : " << Data.AccountBalance ;
cout << endl << "Please enter another Number : " ;
cin  >> Money ;
}

for ( DataClient& C : vClients )
{
if ( C.AccountNumber == AccountNumber )
{
C.AccountBalance -= Money ; 

cout << endl << "Done Successfully , New Balance is : " << C.AccountBalance ; 
}

}

}

void Withdraw2 ()
{

DataClient Data ;
vector <DataClient> vClients ;
vClients = SaveFileInVector( FileName ) ;

string AccountNumber ;
cout << endl << endl << "Enter Account Number : " ;
getline ( cin >> ws , AccountNumber ) ;

while ( !( FindAccountNumber ( AccountNumber , vClients , Data ) ) )
{
cout << endl << "There is not Client exist has this Account Number : ( " << AccountNumber << " ) " ;
cout << endl << "Enter another Account Number : " ;

getline ( cin >> ws , AccountNumber ) ;
}
PrintClientData ( Data ) ;

SubMoneyFromAccount ( AccountNumber , vClients , Data ) ;

SaveVectorInFile ( FileName , vClients ) ;

}


void ShowFirstScreen() 
{
cout << "\n======================================================" ;
cout << "\n\t\t Main Menu Screen" ;
cout << "\n======================================================" ;

cout << endl << "\t\t[1] Show Clients List" ;
cout << endl << "\t\t[2] Add New Client" ;
cout << endl << "\t\t[3] Delete Client" ;
cout << endl << "\t\t[4] Update Client" ;
cout << endl << "\t\t[5] Find Client" ;
cout << endl << "\t\t[6] Transactions" ;
cout << endl << "\t\t[7] Exit" ;

cout << "\n======================================================" ;
}

void GoBackToMainMenu ()
{
cout << endl << endl << "Press any key to go back to main menu..." ;

system ("pause > nul") ;
} 

void GoBackToTransactionMenu ()
{
cout << endl << endl << "Press any key to go back to Transactions Menu..." ;

system ("pause > nul") ;
}


double CalculateAllBalances ( vector <DataClient> vClients )
{
double Value = 0 ;

for ( DataClient C : vClients )
{
Value += C.AccountBalance ;    
}

return Value ;
}

void TotalBalncesScreen ()
{
cout << "\n======================================================" ;
cout << "\n\t\t Total Balances Screen" ;
cout << "\n======================================================" ;    
}
void TotalBalances ()
{
system ("cls") ;

TotalBalncesScreen () ;

vector <DataClient> vClients ;
vClients = SaveFileInVector ( FileName ) ;

if ( vClients.size() == 0 )
{
cout << endl << "\t\t\t\tNo Clients in the File !" ;   
}

double Balances = CalculateAllBalances ( vClients ) ;

PrintAllClientsData ( vClients ) ;

cout << endl << endl << "\t\t\t\tTotal Balances : [ " << Balances << " ]" ;

GoBackToTransactionMenu () ;
}

void WithdrawScreen ()
{
cout << "\n======================================================" ;
cout << "\n\t\t Withdraw Screen" ;
cout << "\n======================================================" ;
}
void Withdraw ()
{
system ("cls") ;

Withdraw2 () ;

GoBackToTransactionMenu () ;
}


void DepositScreen ()
{
cout << "\n======================================================" ;
cout << "\n\t\t Deposit Screen" ;
cout << "\n======================================================" ;
}
void Deposit ()
{
system ("cls") ;
DepositScreen () ;

Deposit2() ;

GoBackToTransactionMenu () ;
}


void TransactionsScreen()
{
cout << "\n======================================================" ;
cout << "\n\t\t Transactions Screen" ;
cout << "\n======================================================" ;

cout << endl << "\t\t[1] Deposit" ;
cout << endl << "\t\t[2] Withdraw" ;
cout << endl << "\t\t[3] Total Balances" ;
cout << endl << "\t\t[4] Main Menu" ;

cout << "\n======================================================" ;
}
void Transactions ()
{
short Choose = 0 ;


do{
system ("cls") ;
TransactionsScreen() ;

cout << endl << "Choose what do you want to do ? [ 1 to 4 ] ? " << endl  ;
cin  >> Choose ;
cin.ignore ( 1 , '\n' ) ;
 
switch ( Choose )
{
case 1 :
    Deposit () ;
    break;

case 2 :
    Withdraw () ;
    break;

case 3 :
    TotalBalances() ;
    break;

case 4 :
    break;

default:
    break;
}

} while ( Choose != 4 ) ;

}

void FindClientScreen ()
{
cout << "\n======================================================" ;
cout << "\n\t\t Find Client Screen" ;
cout << "\n======================================================" ;
}
void FindClient () 
{
system ("cls") ;

string AccountNumber ; 
AccountNumber = ReadAccountNumber("Enter the Account Number you want to find : ") ;

vector <DataClient> vClients ;
vClients =  SaveFileInVector ( FileName ) ;

FindClient2 ( AccountNumber , vClients ) ;

GoBackToMainMenu () ;
}

void UpdateClientScreen ()
{
cout << "\n======================================================" ;
cout << "\n\t\t Update Client Screen" ;
cout << "\n======================================================" ;
}
void UpdateClient () 
{
system ("cls") ;

string AccountNumber ; 
AccountNumber = ReadAccountNumber("Enter the Account Number you want to update : ") ;

vector <DataClient> vClients ;
vClients =  SaveFileInVector ( FileName ) ;

UpdateClient2 ( AccountNumber , vClients ) ;

GoBackToMainMenu () ;
}

void DeleteClientsScreen ()
{
cout << "\n======================================================" ;
cout << "\n\t\t Delete Client Screen" ;
cout << "\n======================================================" ;
}
void DeleteClient () 
{
system ("cls") ;

string AccountNumber ; 
AccountNumber = ReadAccountNumber("Enter the Account Number you want to delete : ") ;

vector <DataClient> vClients ;
vClients =  SaveFileInVector ( FileName ) ;

DeleteClient2( AccountNumber , vClients ) ;

GoBackToMainMenu () ;
}

void AddNewClientScreen ()
{
cout << "\n======================================================" ;
cout << "\n\t\t Add New Client Screen" ;
cout << "\n======================================================" ;
}
void AddNewClient ()
{
system ("cls") ;

AddClients () ;   

GoBackToMainMenu () ;
}

void ShowClientsScreen ()
{
cout << "\n======================================================" ;
cout << "\n\t\t Show Clients Screen" ;
cout << "\n======================================================" ;
}
void ShowClientsList () 
{
system ("cls") ;

ShowClientsScreen () ;

vector <DataClient> vClients ;

vClients = SaveFileInVector ( FileName ) ;

PrintAllClientsData ( vClients ) ;

GoBackToMainMenu () ;
}

void StartProject() 
{
short Choose = 0 ;

do{

system("cls") ;
ShowFirstScreen () ;

cout << endl << "Choose what do you want to do ? [ 1 to 7 ] ? " << endl  ;
cin  >> Choose ;
cin.ignore ( 1 , '\n' ) ;

switch ( Choose )
{

case 1 :
    ShowClientsList () ;
    break;

case 2 :
    AddNewClient () ;
    break;
 
case 3 :
    DeleteClient () ;
    break;
 
case 4 :
    UpdateClient () ;
    break;

case 5 :
    FindClient () ;
    break;

case 6 :    
    Transactions () ;
    break ;

case 7 :
    break;
  
default:
    break;

}
} while ( Choose != 7 ) ;

}

int main ()
{

StartProject() ;

return 0 ;    
}