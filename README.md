ADDITIONAL FEATURES

*Difficulty Levels

I added four difficulty levels that the player can select when starting a new game. Each difficulty level changes the probability of an animal randomly dying each month.

Easy: 0.1%

Normal: 0.3%

Hard: 0.5%

Insufferable: 1.0%

The selected difficulty remains the same throughout the game and is also saved when the player saves their game.

*Random Animal Infections

Every month, there is a 15% chance that a randomly selected healthy animal will become sick. Animals that are already sick cannot be selected again, preventing their illness progression from restarting.

*Animal Health and Illness Progression

Each animal has its own health status that is displayed when the player checks their inventory. There are four health statuses:

Healthy

New Infection

Sick

Critical

An animal's illness progresses each month until it is treated or dies. If an animal goes three full months without receiving medicine, it will die. If that animal's death prevents its species from reproducing, the game immediately ends.

*Medical Treatment

The player starts each game with one medical treatment. I added a menu option that allows the player to select an animal by its inventory number and give it medicine. Successfully treating an animal returns it to a healthy status and removes one medicine from the player's inventory.

Medicine cannot be wasted on healthy animals, and treating an animal does not advance the current month. This allows the player to strategically decide which animals are most important to save.

*Random Medicine Discovery

Every month, there is a 10% chance that the player will discover additional medicine. Each discovery adds one medical treatment to the player's inventory.

Only one random event can occur each month, leaving a 75% chance that neither an infection nor a medicine discovery occurs.

*Randomized Reproduction

The gender of each newborn animal is randomly determined. When there are more eligible mothers than available space on the ark, the program randomly selects which mothers reproduce. This prevents the same species from always receiving priority when the ark is approaching its maximum capacity.

*Multiple Save Slots

Instead of limiting the player to one saved game, I created five individual save slots. This allows the player to have multiple games saved at different months and difficulty levels without losing their previous progress.

*Save Slot Management

Each save slot displays the current month and difficulty level of the saved game. Empty save slots are also identified.

The player can individually overwrite or delete saved games. Before overwriting or deleting an existing saved game, the program asks the player to confirm their decision to prevent accidentally losing their progress.

*Expanded Binary Saving and Loading

I expanded the binary saving and loading system to include the additional features I implemented. Along with the current month, population, species, genders, and ages, the program also saves the difficulty level, available medicine, and each individual animal's illness status.

This allows the player to continue a previously saved game without losing their medicine inventory or resetting the health of their animals.
