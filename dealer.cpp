#include "blackjack.h"
#include <vector>
#include <iostream>
#include <cmath>

//Constructor
dealer::dealer() {
	return;
}

//Give dealer its cards
void dealer::start_round(deck* pdeck) {
	cards.clear();
	for (int i = 0; i < 2; i++) {
		cards.push_back(pdeck->pop_random());
	}
}

//Show only the first card in the dealers hand
void dealer::show_first() {
	std::cout << "Dealer showing: "<< cards[0]->value<<"\n";
}

//Show all cards in dealers hand
void dealer::show_all() {
	std::cout << "Dealer cards: ";
	for (int i = 0; i < cards.size(); i++) {
		if (cards[i]->value == 1) {
			std::cout << "Ace ";
			continue;
		}
		std::cout << cards[i]->value<< " ";
	}
	std::cout << "\n";
}

//Calculate sum of players hand. Takes into account both values of aces
int dealer::card_sum() {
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
	return sum;
}

//Perform dealers turn (Hitting until between 17 and 21)
int dealer::do_turn(deck* pdeck) {
	int sum = card_sum();
	show_all();

	while (sum < 17) {
		card* pcard = pdeck->pop_random();
		cards.push_back(pcard);
		sum = card_sum();
		show_all();
	}
	if (sum > 21) {
		return 0;
	}
	else {
		return sum;
	}
}