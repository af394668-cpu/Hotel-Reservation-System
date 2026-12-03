#include <iostream>

using namespace std;
class Book{
    public:
string type;
bool isAvailable;

Book (string t =" "){
    type = t;
isAvailable =true;
}
};
class Member{
    public:
string name;
Member(string n){
    name = n;
}

    void borrowBook(Book &b){
if(b.isAvailable==true){
    cout<<"borrowBook : "<<b.type<<endl;

}else{
 cout<<"I don’t found any Books "<<b.type<<endl;
}
}
void Returnthebook(Book &b){
    b.isAvailable = true;
    cout<<name<<"(Return the book OF..  :   )"<<b.type<<endl;
}


};

class Library {
public:
    Book books[4] ={
        Book("Psychology : \n"),
        Book("Programming : \n"),
        Book("Math : \n"),
        Book("Physics : \n"),
    };
};
int main()
{

    Library l;
     Member m1("AHEMD : ");
     m1.borrowBook(l.books[0]);
     m1.Returnthebook(l.books[0]);

     m1.borrowBook(l.books[1]);
     m1.Returnthebook(l.books[1]);

     m1.borrowBook(l.books[2]);
     m1.Returnthebook(l.books[2]);

     m1.borrowBook(l.books[3]);
     m1.Returnthebook(l.books[3]);

     m1.borrowBook(l.books[4]);
     m1.Returnthebook(l.books[4]);




    return 0;
