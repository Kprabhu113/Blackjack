#include "blackjack.h"
#include <vector>
#include <iostream>
#include <cmath>


float player::bet_amount = 0;

float player::worth = 0;

//Constructor where starting worth is set
player::player(float starting_amount) {
	worth = starting_amount;
}

//Set private bet_amount variable
void player::set_bet(float bet) {
	if (worth < bet) {
		bet_amount = bet;
	}
	else {
		bet_amount = bet;
		worth -= bet;
	}
}

//Update players private worth value
void player::update_worth(float earnings) {
	worth += earnings;
}

//Create player hand
void player::start_round(deck* pdeck) {
	cards.clear();
	for (int i = 0; i < 2; i++) {
		cards.push_back(pdeck->pop_random());
	}
}

//Hit card 
void player::hit(deck* pdeck) {
	cards.push_back(pdeck->pop_random());
}

//Double card
void player::dbl(deck* pdeck) {
	if (bet_amount > worth) {
		worth = 0;
	}
	else {
		worth -= bet_amount;
	}
	bet_amount *= 2;
	hit(pdeck);
}

//Calculate sum of players hand. Takes into account both values of aces
int player::card_sum() {
	int sum = 0;
	int ace_count = 0;
	for (int i = 0; i < cards.size(); i++) {
		if (cards[i]->value == 1) {
			ace_count += 1;
			continue;
		}
		sum += cards[i]->value;
	}
	if (ace_count > 0) {
		int ace_conversion_num = std::floor((21 - sum) / 11);
		if (ace_count >= ace_conversion_num) {
			sum += 11 * ace_conversion_num;
			sum += 1 * (ace_count - ace_conversion_num);
		}
		else {
			sum += 11 * ace_count;
		}
	}

	std::cout << "Your sum: " << sum <<"\n";

	return sum;
}

void player::show_cards() {
	std::cout << "Your cards: ";
	for (int i = 0; i < cards.size(); i++) {
		if (cards[i]->value == 1) {
			std::cout << "Ace";
			continue;
		}
		std::cout << cards[i]->value<< " ";
	}
	std::cout << "\n";
}

void player::show_worth() {
	std::cout << "Current worth is " << worth<<"\n";
}

float player::get_bet_amount() {
	return bet_amount;
}