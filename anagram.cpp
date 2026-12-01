#include<iostream>
#include<algorithm>
#include<cstdlib>
#include<ctime>
#include<string>
#include<cctype>
#include<fstream>
#include <vector>
using namespace std;

vector<string>load_words(string file_name){
    vector<string> word_list;
    ifstream fin(file_name);

    if(!fin){
        cout<<"File not found!"<<endl;
        return word_list;
    }
    string line;
    while(getline(fin, line)){
        if(!line.empty() && line.back()=='\r') line.pop_back();

        if(line.empty()) continue;
        for(int i=0; i<line.size(); i++){
            line[i]=toupper(line[i]);
        }
        word_list.push_back(line);
    }
    fin.close();
    return word_list;
}

int main(){
srand(time(0));
vector<string> words = load_words("anagram_words.txt");
if(words.empty()) return 1;
int st_size = words.size();
int index= rand()%st_size;
string my_word=words[index];
string scrambled_word= my_word;
do{
    random_shuffle(scrambled_word.begin(),scrambled_word.end());
}while(scrambled_word==my_word);
string guess;
for(int attempt=1;attempt<3;attempt++){
     cout<<"Unscramble this word: "<<scrambled_word<<endl;
        cout<<"Enter your guess: ";
        cin>>guess;

        for(int i=0; i<guess.size(); i++){
            guess[i]=toupper(guess[i]);
        }
if(guess==my_word){
    cout<<"Yee!! You got it!!"<<endl;break;
}
else{
    if(attempt==1){
    cout<<"Oops! Try again"<<endl;}
   else{
                cout<<"Game over! You have used all your attempts."<<endl;
                cout<<"The correct word was: "<<my_word<<endl;
               
            }

}}}