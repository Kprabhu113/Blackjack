#pragma once
#include <string>
#include <vector>


struct card {
	int value;
	std::string suit;
};

enum suits {
	spades,
	hearts,
	clubs,
	diamonds
};


class deck {
private:
	std::vector<std::vector<card*>> cards;
	std::vector<card*> erased_cards;
public:
	static int card_num;
	deck();

	card* pop_random();

	void reset_deck();
};

class dealer{
private:
	std::vector<card*> cards;
public:
	dealer();

	void start_round(deck* pdeck);

	void show_first();

	void show_all();
	
	int do_turn(deck* pdeck);

	int card_sum();


};

class player{
private:
	std::vector<card*> cards;
	static float worth;
	static float bet_amount;
public:
	player(float starting_amount);

	void set_bet(float bet);

	void update_worth(float earnings);

	void hit(deck* pdeck);

	void dbl(deck* pdeck);

	void start_round(deck* pdeck);

	int card_sum();

	void show_cards();

	void show_worth();

	float get_bet_amount();
};