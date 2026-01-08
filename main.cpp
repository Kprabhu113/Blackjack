#include "blackjack.h"
#include <iostream>
#include <cctype>


int main() {
	deck* pdeck = new deck();
	float starting_amount;
	float bet;
	bool exit = false;
	char input;
	int dealer_val;
	int player_val;
	bool player_turn;
	bool busted;

	std::cout << "Enter starting amount: \n";
	std::cin >> starting_amount;


	player* pplayer = new player(starting_amount);
	dealer* pdealer = new dealer();

	while (not exit) {
		dealer_val = 0;
		player_val = 0;
		player_turn = true;
		busted = false;

		pdeck->reset_deck();

		std::cout << "Start new round? [Y/N]\n";
		std::cin >> input;
		input = std::tolower(input);
		if (input == 'y') {
			pplayer->start_round(pdeck);
			pdealer->start_round(pdeck);
		}
		else {
			exit = true;
			continue;
		}

		pplayer->show_worth();
		std::cout << "Enter bet amount\n";
		std::cin >> bet;

		pplayer->set_bet(bet);

		pplayer->show_cards();
		pdealer->show_first();

		while (player_turn) {
			std::cout << "Your turn: Hit [H], Stand [S], Double [D]\n";
			std::cin >> input;
			input = std::tolower(input);
			switch (input) {
			case 'h':
				pplayer->hit(pdeck);
				pplayer->show_cards();
				player_val = pplayer->card_sum();
				if (player_val > 21) {
					std::cout << "You busted\n";
					player_turn = false;
					busted = true;
					continue;
				}
				else if (player_val == 21) {
					std::cout << "You got 21\n";
					player_turn = false;
				}
				break;
			case 'd':
				pplayer->dbl(pdeck);
				pplayer->show_cards();
				player_val = pplayer->card_sum();
				if (player_val > 21) {
					std::cout << "You busted\n";
					busted = true;
				}
				else if (player_val == 21) {
					std::cout << "You got 21\n";
				}
				player_turn = false;
				break;
			case 's':
				player_val = pplayer->card_sum();
				std::cout << "Dealer's Turn\n";
				player_turn = false;
				break;
			default:
				std::cout << "Invalid input\n";
			}

		}
		if (busted) {
			continue;
		}

		dealer_val = pdealer->do_turn(pdeck);
		if (dealer_val == 0) {
			std::cout << "Dealer busted. You win!\n";
			pplayer->update_worth(pplayer->get_bet_amount()*2);
			pplayer->show_worth();
		}
		else if (dealer_val > player_val) {
			std::cout << "You lost\n";
			pplayer->show_worth();
		}
		else if (dealer_val < player_val) {
			std::cout << "You won\n";
			pplayer->update_worth(pplayer->get_bet_amount() * 2);
			pplayer->show_worth();
		}
		else {
			std::cout << "Push\n";
			pplayer->update_worth(pplayer->get_bet_amount());
			pplayer->show_worth();
		}
	}
}
