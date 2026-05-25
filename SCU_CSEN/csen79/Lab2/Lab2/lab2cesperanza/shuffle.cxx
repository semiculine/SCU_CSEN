/*
 * Name: Colin Esperanza
 * Email: cesperanza@scu.edu
 */
#include <iostream>
#include <cstdlib> // Provides rand() function
#include <utility> // Provides swap() function, more efficient than in <algorithm> due to its "move" properties.
#include "card.h"
#include "deck.h"

namespace lab2cesperanza {
	// implement Fisher-Yates here
	void Deck::shuffle(void) 
	{

		// Iterate through the list from back to front
		for(int i = cards.length() - 1; i >= 0; i--)
		{
			// Generate a random number between 0 and index i
			int rand_card = rand() % i;
			// Swap element at index i with the element at the random index rand_card
			swap();
		}
	}

	// deal out one card
	const Card &Deck::deal() {
		return cards[0];	// replace this line with your implementation of the function.
	}
}

