#include <iostream>
#include <stdlib.h>
#include <vector>
#include <map>
#include <ctime>
#include <cctype>
#include <algorithm>
#include <limits>

using namespace std;

// Important helper functions
void clearTerminal();
int validateIntInput(string prompt);
char validateCharInput(string prompt);

// Structs
struct player{

    vector<string> hand;
    map<int, int> playerChips; // Key: Chip number / Value: chip amount
    int totalCardVal;
    int amountBet;
    int currentCashAmount;
    bool hasBusted = false;

    void bet(){

        int totalAmount = 0; // total value amount of the chips
        int chosenChipDenom;
        bool finalizeBet = false;

        while(!finalizeBet){

            int bettings = 0;
            bool invalidAmount = false;

            chosenChipDenom = validateIntInput("Choose your chip denomination (1, 5, 10, 25, 50, 100) [0 to exit if you have already made a bet, 2 to check your chip pile]: ");

            // If player has already bet and wants to exit betting
            if(chosenChipDenom == 0 && totalAmount > 0){
                finalizeBet = true;
            }
            // Checking to see if the player has bet, if not, they cannot exit betting
            else if(chosenChipDenom == 0 && totalAmount <= 0){
                cout << endl << "Bet yo shit bitch" << endl;
            }
            // If the player wants to see their chip pile
            else if(chosenChipDenom == 2){
                cout << endl;
                for(auto chips : playerChips){
                    cout << chips.first << " : " << chips.second << endl;
                }
                cout << endl;
            }
            // The main betting mechanic
            else{
                switch(chosenChipDenom){
                    case 1:
                        cout << "1 : " << playerChips.at(chosenChipDenom) << endl;
                        bettings = validateIntInput("You look at your chips of 1s\nHow many shall you bet? (0 to cancel): ");
                        if(bettings <= playerChips.at(chosenChipDenom) && bettings > 0){
                            totalAmount += 1 * bettings;
                            playerChips.at(chosenChipDenom) -= bettings;
                        }
                        else if(bettings == 0){
                            break;
                        }
                        else{
                            cout << "\nSorry, but you don't have enough\n";
                            invalidAmount = true;
                        }
                        break;
                    case 5:
                        cout << "5 : " << playerChips.at(chosenChipDenom) << endl;
                        bettings = validateIntInput("You look at your chips of 1s\nHow many shall you bet? (0 to cancel): ");
                        if(bettings <= playerChips.at(chosenChipDenom) && bettings > 0){
                            totalAmount += 5 * bettings;
                            playerChips.at(chosenChipDenom) -= bettings;
                        }
                        else if(bettings == 0){
                            break;
                        }
                        else{
                            cout << "\nSorry, but you don't have enough\n";
                            invalidAmount = true;
                        }
                        break;
                    case 10:
                        cout << "10 : " << playerChips.at(chosenChipDenom) << endl;
                        bettings = validateIntInput("You look at your chips of 1s\nHow many shall you bet? (0 to cancel): ");
                        if(bettings <= playerChips.at(chosenChipDenom) && bettings > 0){
                            totalAmount += 10 * bettings;
                            playerChips.at(chosenChipDenom) -= bettings;
                        }
                        else if(bettings == 0){
                            break;
                        }
                        else{
                            cout << "\nSorry, but you don't have enough\n";
                            invalidAmount = true;
                        }
                        break;
                    case 25:
                        cout << "25 : " << playerChips.at(chosenChipDenom) << endl;
                        bettings = validateIntInput("You look at your chips of 1s\nHow many shall you bet? (0 to cancel): ");
                        if(bettings <= playerChips.at(chosenChipDenom) && bettings > 0){
                            totalAmount += 25 * bettings;
                            playerChips.at(chosenChipDenom) -= bettings;
                        }
                        else if(bettings == 0){
                            break;
                        }
                        else{
                            cout << "\nSorry, but you don't have enough\n";
                            invalidAmount = true;
                        }
                        break;
                    case 50:
                        cout << "50 : " << playerChips.at(chosenChipDenom) << endl;
                        bettings = validateIntInput("You look at your chips of 1s\nHow many shall you bet? (0 to cancel): ");
                        if(bettings <= playerChips.at(chosenChipDenom) && bettings > 0){
                            totalAmount += 50 * bettings;
                            playerChips.at(chosenChipDenom) -= bettings;
                        }
                        else if(bettings == 0){
                            break;
                        }
                        else{
                            cout << "\nSorry, but you don't have enough\n";
                            invalidAmount = true;
                        }
                        break;
                    case 100:
                        cout << "100 : " << playerChips.at(chosenChipDenom) << endl;
                        bettings = validateIntInput("You look at your chips of 1s\nHow many shall you bet? (0 to cancel): ");
                        if(bettings <= playerChips.at(chosenChipDenom) && bettings > 0){
                            totalAmount += 100 * bettings;
                            playerChips.at(chosenChipDenom) -= bettings;
                        }
                        else if(bettings == 0){
                            break;
                        }
                        else{
                            cout << "\nSorry, but you don't have enough\n";
                            invalidAmount = true;
                        }
                        break;
                    default:
                        cout << "\nYour chosen denomination does not exist. Try again.\n";
                        break;
                }

                bool isAllFinalized = false;

                while(!isAllFinalized){
                    if(bettings != 0 && !invalidAmount){
                        char chosenToFinalize = validateCharInput("Will that be all? (Y | N): ");

                        if(chosenToFinalize == 'Y' || chosenToFinalize == 'y'){
                            finalizeBet = true;
                            isAllFinalized = true;
                        }
                        else if(chosenToFinalize == 'N' || chosenToFinalize == 'n'){
                            isAllFinalized = true;
                        }
                        else{
                            cout << "Invalid input. Try Again.\n";
                        }
                    }
                }
            }
        }

        clearTerminal();

        amountBet = totalAmount;
    }

    // Check to see if the player has blackjack, if so, return true
    // BlackJack cannot be detected if the entire card, meaning the string, containing both the rank and the suit are together.
    // So to properly compare, we must access the first character containing the rank by doing "hand.at(x).at(y)" x is the
    // card at hand and y is the specific character we would like to access in the string.
    bool hasBlackJack(){
        // If the first card is an Ace and second card is any 10 value card and there must only be 2 cards at hand
        // 10 is separated into '1' and '0' as there is no "10" character in the ASCII table.
        if((hand.at(0).at(0) == 'A' && ((hand.at(1).at(0) == '1' && hand.at(1).at(1) == '0') || hand.at(1).at(0) == 'J' || hand.at(1).at(0) == 'Q' || hand.at(1).at(0) == 'K')) && hand.size() == 2){
            return true;
        }
        // If the first card is a 10-value card and second card is an Ace and there must only be 2 cards at hand
        // 10 is separated into '1' and '0' as there is no "10" character in the ASCII table.
        else if((((hand.at(0).at(0) == '1' && hand.at(0).at(1) == '0') || hand.at(0).at(0) == 'J' || hand.at(0).at(0) == 'Q' || hand.at(0).at(0) == 'K') && hand.at(1).at(0) == 'A') && hand.size() == 2){
            return true;
        }
        // If there is no blackjack
        return false;
    }

};

struct dealer{

    vector<string> dealerHand;
    bool revealHand = false;
    int totalCardVal;

    // Dealing cards at the start of the game
    void dealCards(vector<string>& shoe, map<string, player>& players){

        bool dealtAllCards = false;

        while(!dealtAllCards){
            
            if(!shoe.empty()){
                dealerHand.push_back(shoe.front());
                shoe.erase(shoe.begin());
            }

            for(auto& p : players){
                if(!shoe.empty()){
                    p.second.hand.push_back(shoe.front());
                    shoe.erase(shoe.begin());
                }
            }

            dealtAllCards = true;
            for(auto p : players){
                if(p.second.hand.size() != 2 || dealerHand.size() != 2){
                    dealtAllCards = false;
                    break;
                }
            }

        }
        
    }

    // Check to see if the dealer has blackjack, if so, dealer auto wins
    bool hasBlackJack(){
        // If the first card is an Ace and second card is any 10-value card and there are only 2 cards on dealer's hand
        // 10 is separated into '1' and '0' as there is no "10" character in the ASCII table.
        if((dealerHand.at(0).at(0) == 'A' && ((dealerHand.at(1).at(0) == '1' && dealerHand.at(1).at(1) == '0') || dealerHand.at(1).at(0) == 'J' || dealerHand.at(1).at(0) == 'Q' || dealerHand.at(1).at(0) == 'K')) && dealerHand.size() == 2){
            cout << "{!! Dealer Has blackjack !!}\n";
            return true;
        }
        // If the first card is a 10-value card and second card is an Ace and there are only 2 cards on dealer's hand
        // 10 is separated into '1' and '0' as there is no "10" character in the ASCII table.
        else if((((dealerHand.at(0).at(0) == '1' && dealerHand.at(0).at(1) == '0') || dealerHand.at(0).at(0) == 'J' || dealerHand.at(0).at(0) == 'Q' || dealerHand.at(0).at(0) == 'K') && dealerHand.at(1).at(0) == 'A') && dealerHand.size() == 2){
            cout << "{!! Dealer Has blackjack !!}\n";
            return true;
        }
        // Check to see if the first card is any of the BlackJack cards. If not, then dealer has no BlackJack
        else if(dealerHand.at(0).at(0) == 'A' || (dealerHand.at(0).at(0) == '1' && dealerHand.at(0).at(1) == '0') || dealerHand.at(0).at(0) == 'J' || dealerHand.at(0).at(0) == 'Q' || dealerHand.at(0).at(0) == 'K'){
            cout << "{!! Dealer does not have BlackJack !!}\n";
        }

        return false;
    }
    

    // Giving player more cards if they hit
    void dealToPlayer(player& Player, vector<string>& shoeRef){
        Player.hand.push_back(shoeRef.at(0));
        shoeRef.erase(shoeRef.begin());
    }

    // The dealer can give themselves a card when against the player(s)
    void dealToSelf(vector<string>& shoeRef){
        dealerHand.push_back(shoeRef.at(0));
        shoeRef.erase(shoeRef.begin());
    }
    
};

/* ------  Function initialization  ------ */
// Initializing functions
void initCardDeck(vector<string>& mainCardArray, vector<string> rankArray, vector<string> suitArray);
void initShoeDecks(vector<string> mainCardArray, vector<string>& shoeArray, int numOfDecks);
void initPlayerChips(map<string, player>& players, vector<int> chipDenomRef);
void shuffleShoe(vector<string>& shoeArray);
void startGame(vector<string>& shoe, map<string, player>& players, dealer Dealer);

// Gameplay functions
void playerTurn(map<string, player>& players, dealer& Dealer, vector<string>& shoe);
void dealerTurn(map<string, player>& players, dealer& Dealer, vector<string>& shoe);

// Helper functions
void UI(map<string, player> players, dealer Dealer);
void countCardVal(player& Player);
void countCardVal(dealer& Dealer);
void toChipConversion(player& p, int amount);
int toCashConversion(player& p);
bool hasLostAllMoney(player p);
void showChipPile(player Player);

int main(){

    const vector<string> ranks = {"A","2","3","4","5","6","7","8","9","10","J","Q","K"};
    const vector<string> suits = {"[<3-]","[<3]","[<>]","[c3-]"};
    const vector<int> chipDenom = {1, 5, 10, 25, 50, 100};
    const int numOfDecks = 6;
    vector<string> deckOfCards;
    vector<string> shoe;
    vector<string> brokePlayers;
    map<string, player> players;
    dealer Dealer;
    bool continueGame = true;
    char playerDecision;

    initCardDeck(deckOfCards, ranks, suits);
    initShoeDecks(deckOfCards, shoe, numOfDecks);
    shuffleShoe(shoe);

    // Debugging: To see the shoe's contents
    /*
    for(string s : shoe){
        cout << s << " ";
    }
    */

    startGame(shoe, players, Dealer);

    initPlayerChips(players, chipDenom);

    while(continueGame){

        if(!players.empty()){

            // Betting phase
            for(auto& p : players){
                cout << "\n--- " << p.first << " is betting ---\n";
                p.second.bet();
            }

            // Dealing cards
            Dealer.dealCards(shoe, players);

            UI(players, Dealer);

            // Check to see if the dealer has drawn a blackjack when an Ace appears. If it is blackjack, dealer auto wins
            if(!Dealer.hasBlackJack()){
                playerTurn(players, Dealer, shoe);
                dealerTurn(players, Dealer, shoe);
            }
            else{
                cout << "Dealer has gotten a BlackJack! Taking all losing player's bets.\n";
                
                // Making sure players with a blackjack won't lose their money as they pushed
                for(auto& p : players){
                    if(p.second.hasBlackJack()){

                        cout << endl << p.first << " has pushed. Returning their initial bet of: " << p.second.amountBet << endl;

                        toChipConversion(p.second, p.second.amountBet);
                    }
                    // For displaying all losing player's cash amount
                    else{
                        cout << p.first << "'s current balance: $" << toCashConversion(p.second) << endl;
                    }
                }

            }

            playerDecision = validateCharInput("\nWould you like to play again? (Y / N): ");

            if(playerDecision == 'Y' || playerDecision == 'y'){

                clearTerminal();

                for(auto& p : players){
                    // Check if there are any players who cannot bet anymore and Clearing all of the player's hand when going to the next game
                    if(hasLostAllMoney(p.second)){
                        brokePlayers.push_back(p.first); // Add players that have no money left to play into a vector list
                        cout << p.first << " has lost all of their money. They have decided to leave the table..." << endl;
                    }

                    p.second.hand.clear(); // Clear their hands from the previous game
                    p.second.amountBet = 0; // Reset their betting amount to 0
                }

                // Clears out the players that are unable to play from the player list
                for(string& name : brokePlayers){
                    players.erase(name);
                }

                // Clear out the brokePlayers vector list to reset for the next broke players
                brokePlayers.clear();

                // Clearing all the cards from dealer's hand
                Dealer.dealerHand.clear();

                // Restarting the bool value to stop dealer from revealing hand every new round
                Dealer.revealHand = false;

                // Resetting the player's bust boolean value back to false
                for(auto& p : players){
                    if(p.second.hasBusted){
                        p.second.hasBusted = false;
                    }
                }

                // --- Cards will be dealt again when it loops back to the top ---

            }
            else if(playerDecision == 'N' || playerDecision == 'n'){
                continueGame = false;
            }
            else{
                cout << "\nInvalid input.";
            }
        }
        else{
            cout << endl << "!!! [No more players are present on the table. Game will be automatically closed.] !!!";
            continueGame = false;
        }
    }

    return 0;
}

// Initializing functions
void initCardDeck(vector<string>& mainCardArray, vector<string> rankArray, vector<string> suitArray){

    for(string rank : rankArray){
        for(string suit : suitArray){
            mainCardArray.push_back(rank + suit);
        }
    }

}

void initShoeDecks(vector<string> mainCardArray, vector<string>& shoeArray, int numOfDecks){

    int currentDeckNum = 0;

    while(currentDeckNum < numOfDecks){
        for(string card : mainCardArray){
            shoeArray.push_back(card);
        }
        currentDeckNum++;
    }

}

void shuffleShoe(vector<string>& shoeArray){

    srand(time(0));
    vector<string> tempShoeArray;
    vector<string> shoeFirstHalf;
    vector<string> shoeSecondHalf;

    // Splitting the deck into two parts
    for(int i = 0; i < shoeArray.size(); i++){
        if(i != (shoeArray.size() / 2)){
            shoeFirstHalf.push_back(shoeArray[i]);
        }
        else if(i > (shoeArray.size() / 2)){
            shoeSecondHalf.push_back(shoeArray[i]);
        }
    }

    // Shuffling the first half
    for(int i = shoeFirstHalf.size() - 1; i >= 0; i--){

        int randIdx = rand() % (i + 1);
        swap(shoeFirstHalf.at(i), shoeFirstHalf.at(randIdx));

    }

    // Shuffling the second half
    for(int i = shoeSecondHalf.size() - 1; i >= 0; i--){

        int randIdx = rand() % (i + 1);
        swap(shoeSecondHalf.at(i), shoeSecondHalf.at(randIdx));

    }

    // Inserting both shuffled parts into a temporary main array
    for(string card : shoeFirstHalf){
        tempShoeArray.push_back(card);
    }

    for(string card : shoeSecondHalf){
        tempShoeArray.push_back(card);
    }

    // Shuffling the main array
    for(int i = tempShoeArray.size() - 1; i >= 0; i--){

        int randIdx = rand() % (i + 1);
        swap(tempShoeArray.at(i), tempShoeArray.at(randIdx));

    }

    shoeArray = tempShoeArray;

}

void initPlayerChips(map<string, player>& players, vector<int> chipDenomRef){

    for(auto& p : players){

        int playerCash = 0;
        int maxCash = 15000;
        int minCash = 1;
        bool validAmount = false;

        // Initializing the player's chip array
        for(int chipDenom : chipDenomRef){
            p.second.playerChips.insert({chipDenom, 0});
        }

        // Getting input for the amount of cash the player wants to put in
        while(!validAmount){
            playerCash = validateIntInput("Enter your cash amount (min = $" + to_string(minCash) + ", max = $" + to_string(maxCash) + "): ");

            if(playerCash <= maxCash && playerCash >= minCash){
                p.second.currentCashAmount = playerCash;
                toChipConversion(p.second, playerCash);
                validAmount = true;
            }
            else if(playerCash > maxCash){
                cout << "\nWe get it, you got money. You can stop flexing it now.\n";
            }
            else{
                cout << "\nGet out.\n";
            }

        }

    }

    clearTerminal();

}

void startGame(vector<string>& shoe, map<string, player>& players, dealer Dealer){

    bool flag = true;
    int numOfPlayers;

    while(flag){
        numOfPlayers = validateIntInput("Enter number of players: ");

        if(numOfPlayers > 7){
            cout << "You have exceeded the maximum amount of players. The table can only hold 7 players in total.\n";
        }
        else{
            flag = false;
        }

    }

    clearTerminal();

    // Creating new players and adding them into the array
    for(int i = 0; i < numOfPlayers; i++){
        players.emplace("Player " + to_string(i + 1), player{});
    }

    // Burn first card
    shoe.erase(shoe.begin());

}

// Gameplay functions
void playerTurn(map<string, player>& players, dealer& Dealer, vector<string>& shoe){

    for(auto& p : players){

        bool turnEnded = false;

        while(!turnEnded){

            cout << endl << p.first << "'s current hand: ";

            for(string card : p.second.hand){
                cout << card << " ";
            }

            countCardVal(p.second); // Updates the player's current card value every turn

            cout << "Total value: " << p.second.totalCardVal << endl;

            if(p.second.totalCardVal <= 21 && !p.second.hasBlackJack()){
                char playerChoice = validateCharInput(p.first + " would you like to hit or stay (h / s): ");

                    switch(playerChoice){
                        case 'h':
                            cout << "\nHit\n";
                            Dealer.dealToPlayer(p.second, shoe);
                            break;
                        case 's':
                            cout << "\nStay\n";
                            turnEnded = true;
                            break;
                        default:
                            cout << "\nKill yourself\n";
                            break;
                    }
            }
            else if(p.second.hasBlackJack()){
                cout << p.first << " got BlackJack. I ain't allowing you to fuck it up by hitting.\n";
                turnEnded = true;
            }
            else{
                cout << "\nBUST!\n";
                p.second.hasBusted = true;
                cout << p.second.hasBusted;
                turnEnded = true;
            }
        }

    }

}

void dealerTurn(map<string, player>& players, dealer& Dealer, vector<string>& shoe){

    Dealer.revealHand = true;
    int amountOfPlayersBust = 0;
    bool allPlayersBust = false;

    // initializing the dealer's total card value
    countCardVal(Dealer);

    UI(players, Dealer);
    
    // Counting the amount of players that have busted
    for(auto p : players){
        if(p.second.hasBusted){
            amountOfPlayersBust += 1;
        }
    }

    // Checking to see if all players have busted
    if(amountOfPlayersBust == players.size()){
        allPlayersBust = true;
    }

    if(!allPlayersBust){
        // Dealer logic
        bool dealerTurn = true;

        while(dealerTurn){

            if(Dealer.totalCardVal <= 16){
                Dealer.dealToSelf(shoe);
                cout << "Dealer has drawn: " << Dealer.dealerHand.back() << endl;
                countCardVal(Dealer);
            }
            else if(Dealer.totalCardVal >= 17){
                cout << "Dealer's final hand: ";
                for(string card : Dealer.dealerHand){
                    cout << card << " ";
                }
                countCardVal(Dealer);
                cout << " Total Value: " << Dealer.totalCardVal << endl;
                dealerTurn = false;
            }

        }
    }
    else{

        cout << "\n!!!!! [ALL PLAYERS HAVE BUSTED!] !!!!!";
        cout << "\n----- Taking all player bets -----\n";

        for(auto p : players){
            cout << p.first << "'s current balance: $" << toCashConversion(p.second) << endl;
            p.second.currentCashAmount = toCashConversion(p.second);
        }

    }

    // If dealer busts
    if(Dealer.totalCardVal > 21 && !allPlayersBust){

        cout << "\n!!!!! [Dealer has Busted!] !!!!!";
        cout << "\n----- Paying back winners! and taking away bets from losers ;< -----\n";

        // Giving back all the players their chips
        for(auto& p : players){
            
            // Doesn't have to check if the player's card value is larger than the Dealer's as it is impossible since the dealer busts
            if(!p.second.hasBusted){
                // Pointer variable
                // Get the memory address of the player's amount bet and store it into the pointer
                int* playerBet = &p.second.amountBet;

                // If player has blackjack we payout at 3:2 ratio or x1.5
                if(p.second.hasBlackJack()){

                    cout << "Well lucky you :), " << p.first << "'s initial bet of: $" << p.second.amountBet << ", has been raised to: $" << ((*playerBet * 1.5) + *playerBet) << endl;

                    toChipConversion(p.second, (p.second.amountBet * 1.5) + p.second.amountBet);
                    p.second.currentCashAmount = toCashConversion(p.second);
                }
                // If not then pay them at the normal 1:1 ratio rate
                else{
                    cout << p.first << "'s initial bet of: $" << p.second.amountBet << ", has been raised to: $" << (*playerBet * 2) << endl;
                    toChipConversion(p.second, p.second.amountBet * 2);
                    p.second.currentCashAmount = toCashConversion(p.second);
                }
            }
            // If the player has busted
            else if(p.second.hasBusted){
                cout << p.first << " has busted, taking away their bet of: $" << p.second.amountBet << " current balance: $" << toCashConversion(p.second) << endl;
                p.second.currentCashAmount = toCashConversion(p.second);
            }
            // If the player pushed
            else if(p.second.totalCardVal == Dealer.totalCardVal){
                toChipConversion(p.second, p.second.amountBet);
                cout << p.first << " has pushed, returning their bet of: $" << p.second.amountBet << " current balance: $" << toCashConversion(p.second) << endl;
                p.second.currentCashAmount = toCashConversion(p.second);
            }
        }
    }
    // If dealer stays
    else if(Dealer.totalCardVal <= 21 && !allPlayersBust){

        cout << "\n!!!!! [Dealer stays!] !!!!!";
        cout << "\n----- Taking away losing player's bets and Paying back winners! -----\n";

        // Giving back the bets for players that pushed, players that won and players with blackjacks
        for(auto& p : players){
            // If player pushed
            if(p.second.totalCardVal == Dealer.totalCardVal && !p.second.hasBlackJack()){

                cout << endl << p.first << " has pushed. Returning their bet of: $" << p.second.amountBet << endl;

                toChipConversion(p.second, p.second.amountBet);
                p.second.currentCashAmount = toCashConversion(p.second);
            }
            // If player won
            else if(p.second.totalCardVal > Dealer.totalCardVal && !p.second.hasBusted && !p.second.hasBlackJack()){

                // Pointer variable
                // Get the memory address of the player's amount bet and store it into the pointer
                int* playerBet = &p.second.amountBet;

                cout << endl << p.first << " has beaten the dealer's card value. Doubling their initial bet from: $" << p.second.amountBet << ", to: $" << (*playerBet * 2) << endl; // Dereferenced the pointer to get the value stored in that memory address

                toChipConversion(p.second, p.second.amountBet * 2);
                p.second.currentCashAmount = toCashConversion(p.second);
            }
            // If player has blackjack
            else if(p.second.hasBlackJack()){

                // Pointer variable
                // Get the memory address of the player's amount bet and store it into the pointer
                int* playerBet = &p.second.amountBet;

                cout << endl << p.first << " has drawn a natural BlackJack. Doubling their initial bet with extra ;) from: $" << p.second.amountBet << " to: $" << ((*playerBet * 1.5) + *playerBet) << endl; // Dereferenced the pointer to get the value stored in that memory address

                toChipConversion(p.second, (p.second.amountBet * 1.5) + p.second.amountBet);
                p.second.currentCashAmount = toCashConversion(p.second);
            }
            // If player has busted
            else if(p.second.hasBusted){

                cout << endl << p.first << " has busted. Taking away their initial bet of: $" << p.second.amountBet << ", from: $" << p.second.currentCashAmount << ", to now: $" << toCashConversion(p.second) << endl;
                p.second.currentCashAmount = toCashConversion(p.second);

            }
            // If player lost due to lower card value than dealer
            else if(!p.second.hasBusted && p.second.totalCardVal < Dealer.totalCardVal){

                cout << endl << p.first << " has lost to a lower card value than the dealer's. Taking away their initial bet of: $" << p.second.amountBet << ", from: $" << p.second.currentCashAmount << ", to now: $" << toCashConversion(p.second) << endl;
                p.second.currentCashAmount = toCashConversion(p.second);

            }
        }

    }

}

// Helper functions
void toChipConversion(player& p, int amount){

    // Takes in the amount the player has given and is used to keep track of the amount after segregating
    int currentAmount = amount;

    /* Calculating the denominations */
    // Using the idea of Integer division. Whenever a value is divided and is left with a floating value, integer division keeps
    // the whole number and removes everything after the decimal. We then use modulo to let the "currentAmount" take in the remaining
    // amount after the integer division.
    // Example: If player enters an amount of 147
    int numOfHundred = currentAmount / 100; // (147 / 100) = 1.47, integer division makes it into 1(.47) completely omiting the decimal value.
    currentAmount %= 100; // currentAmount = 147 % 100, currentAmount = 47.
    // Since we only used "currentAmount" to divide the value and assign it to "numOfHundred", we need to update the variable.
    // "currentAmount" is still 147 because we didn't reassign it with a different value, only "numOfHundred" did.

    int numOfFifty = currentAmount / 50;
    currentAmount %= 50;

    int numOfTwentyFive = currentAmount / 25;
    currentAmount %= 25;

    int numOfTen = currentAmount / 10;
    currentAmount %= 10;

    int numOfFive = currentAmount / 5;
    currentAmount %= 5;

    int numOfOne = currentAmount;

    // We add to their total
    for(auto& chip : p.playerChips){
        
        switch(chip.first){

            case 1:
                chip.second += numOfOne;
                break;
            case 5:
                chip.second += numOfFive;
                break;
            case 10:
                chip.second += numOfTen;
                break;
            case 25:
                chip.second += numOfTwentyFive;
                break;
            case 50:
                chip.second += numOfFifty;
                break;
            case 100:
                chip.second += numOfHundred;
                break;

        }

    }

}

int toCashConversion(player& p){

    int hundredChips = 100 * p.playerChips.at(100);
    int fiftyChips = 50 * p.playerChips.at(50);
    int twentyFiveChips = 25 * p.playerChips.at(25);
    int tenChips = 10 * p.playerChips.at(10);
    int fiveChips = 5 * p.playerChips.at(5);
    int oneChips = p.playerChips.at(1);

    return hundredChips + fiftyChips + twentyFiveChips + tenChips + fiveChips + oneChips;

}

void UI(map<string, player> players, dealer Dealer){

    for(auto p : players){
        cout << p.first << " has bet: " << p.second.amountBet << endl;
    }

    if(!Dealer.revealHand){
        cout << "Dealer's hand: " << Dealer.dealerHand.at(0) << " --" << endl;
    }
    else if(Dealer.revealHand){
        cout << "Dealer's hand: " << Dealer.dealerHand.at(0) << " " << Dealer.dealerHand.at(1) << " Total value: " << Dealer.totalCardVal << endl;
    }
    
    for(auto p : players){
        cout << p.first << "'s hand: ";
        for(string card : p.second.hand){
            cout << card << " ";
        }

        cout << "Total Value: " << p.second.totalCardVal << endl;

    }

}

void countCardVal(player& Player){

    int totalValue = 0;
    int totalAceNum = 0; // Counts the amount of aces in the player's hand

    // Separating the rank and the suit from the cards
    for(string cardVal : Player.hand){

        size_t bracketIndex = cardVal.find('['); // Finding the first index of the beginning of the square bracket (Which contains the suit)

        string rank = cardVal.substr(0, bracketIndex); // beginning at index 0 as the rank is there and ending at the index of the first '['

        if(rank == "J" || rank == "Q" || rank == "K"){
            rank = "10";
        }
        else if(rank == "A"){
            totalAceNum++;
            rank = "11";
        }

        totalValue += stoi(rank); // Totalling the ranks and changing the string into an int value

    }

    // Handles the Ace logic {1 or 11}
    while(totalValue > 21 && totalAceNum > 0){
        totalValue -= 10;
        totalAceNum--;
    }

    Player.totalCardVal = totalValue;

}

void countCardVal(dealer& Dealer){

    int totalValue = 0;
    int totalAceNum = 0; // Counts the amount of aces in the dealer's hand

    // Separating the rank and the suit from the cards
    for(string cardVal : Dealer.dealerHand){

        size_t bracketIndex = cardVal.find('['); // Finding the first index of the beginning of the square bracket (Which contains the suit)

        string rank = cardVal.substr(0, bracketIndex); // beginning at index 0 as the rank is there and ending at the index of the first '['

        if(rank == "J" || rank == "Q" || rank == "K"){
            rank = "10";
        }
        else if(rank == "A"){
            totalAceNum++;
            rank = "11";
        }

        totalValue += stoi(rank); // Totalling the ranks and changing the string into an int value

    }

    // Handles the Ace logic {1 or 11}
    while(totalValue > 21 && totalAceNum > 0){
        totalValue -= 10;
        totalAceNum--;
    }

    Dealer.totalCardVal = totalValue;

}

void clearTerminal(){
    system("cls");
}

void showChipPile(player Player){

    for(auto chip : Player.playerChips){
        cout << chip.first << " : " << chip.second << endl;
    }

}

bool hasLostAllMoney(player p){

    // iterating through each chip denomination
    for(auto chipVal : p.playerChips){
        // If there is a chip denom that is bigger than 0, then the player hasn't lost everything
        if(chipVal.second > 0){
            return false;
        }
    }

    // If it gets out of the for loop, that means all chip denom is 0 and player has lost everything
    return true;

}

int validateIntInput(string prompt){
    int val;

    while(true){
        cout << prompt;
        cin >> val;

        if(cin.fail()){
            cin.clear(); // Clear fail state
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clear input buffer
            cout << "Invalid input. Was expecting an Integer number." << endl;
        }
        else{
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clearing any extra characters
            return val;
        }
    }
}

char validateCharInput(string prompt){
    char val;

    while(true){
        cout << prompt;
        cin >> val;

        if(cin.fail()){
            cin.clear(); // Clear fail state
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clear input buffer
            cout << "Invalid input. Was expecting a character value." << endl;
        }
        else{
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clearing any extra characters
            return val;
        }
    }
}
