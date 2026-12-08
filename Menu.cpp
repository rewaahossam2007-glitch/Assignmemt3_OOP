#include <iostream>
#include <limits>
#include <memory>
#include "Numerical_Tic_Tac_Toe.h"
#include "infinity_tic_tac_toe.h"
#include "Menu.h"
using namespace std;

void Menu::display()const {

        cout << "\n---------------------------------" << endl;
        cout << "\n         Choose a Game:      " << endl;
        cout << "---------------------------------" << endl;
        cout << "1. Numerical Tic-Tac-Toe\n "<<endl;
        cout << "2. Infinity Tic-Tac-Toe\n"<<endl;
        cout << "3. Exit"<<endl;
}        

        int Menu::get_choice()const{
            int choice;
            cout <<"Enter choice:";
            if (!(cin >> choice)){
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(),'\n');
                return -1;
            }
            return choice;
        }
        void Menu:: start_numerical(){
            auto board = make_shared<Numerical_Tic_Tac_Toe_Board>();
            auto ui = make_shared<Numerical_Tic_Tac_ToeConsoleUI>();
            auto players = ui->setup_players();

            bgf::GameEngine<int> engine(board,players,ui);
            engine.run();
        }

        void Menu:: start_infinity(){
            auto board = make_shared<InfinityBoard>();
            auto ui = make_shared<InfinityUI>();
            auto players = ui->setup_players();

            bgf::GameEngine<char> engine(board,players,ui);
            engine.run();
        }

        void Menu:: run(){
            int choice = -1;
            while (choice !=3){
                display();
                choice = get_choice();

                if (choice == 1){
                   start_numerical();
                }else if (choice == 2){
                    start_infinity();
                }else if (choice == 3){
                    cout << " Exiting.........\n"<<endl;
                }else{
                    cout << "Invalid choice: please try again \n"<<endl;
                }
                
                
            }
            
            
        }


        


