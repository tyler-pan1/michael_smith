#ifndef CARD_H
#define CARD_H
/*
Card

Playing card class. Stores rank, suit, enhancement, edition, permanent
upgrade bonuses, and current health. Attack, starting health, and cost are
not stored; they are computed every time from the formula below, so
enhancements, editions, suits, and ranks can be swapped or undone without
losing upgrades. Also draws the card with FEHImages. Includes 3 enum classes:
Suit (four suits), Enhancement (card materials), Edition (foil, holographic,
polychrome).

Stat formula (all division rounds down):
    attack:
        a = base * enhancement% + attackBonus + edition + suit
        a = 0 if a < 0, or if enhancement is Stone
        Spades: a = a * 50%, but at least 1 if a was at least 1 before halving
    starting health:
        h = base * enhancement% + healthBonus + edition + suit
        h = at least 1
    cost:
        c = base * enhancement% + costBonus + suit
        c = at least 1
        c = c + edition, then at least 0 (only editions can make a card free)

    Enhancement %:  None/Gold: 100% all   Stone: attack 0%, health 200%, cost 50%
                    Glass: attack 150%, health 50%, cost 100%
    Edition:        Foil: +1 attack, +1 health   Holographic: -2 cost
                    Polychrome: -2 cost, +1 attack, +1 health
    Suit:           Clubs: none   Spades: +1 cost, -1 health, attack x50%
                    Hearts: -1 attack   Diamonds: -1 attack, -1 health

Suit abilities (Spades multi-hit, Hearts mender, Diamonds investment) and
Gold/Steel effects are handled by the combat and reward code

function descriptions:
    Card(int rank, Suit suit = Suit::Clubs, Enhancement enhancement = Enhancement::None,
         Edition edition = Edition::None):
        constructor
        requires:
            1 <= rank <= 13
        ensures:
            rank, suit, enhancement, and edition are set from the parameters
            all bonuses == 0
            getHealth() == getStartingHealth()
        throws error if rank is out of range

    int getAttack() const, int getStartingHealth() const, int getCost() const:
        ensures:
            returns the stat computed from the formula above

    void setRank(int), setSuit(Suit), setEnhancement(Enhancement), setEdition(Edition),
    setAttackBonus(int), setHealthBonus(int), setCostBonus(int):
        changes the stored value; meant for use outside a match (shop)
        requires (setRank only):
            1 <= rank <= 13
        ensures:
            the stored value is changed, everything else is kept
            getHealth() == getStartingHealth()
        throws error (setRank only) if rank is out of range

    void setHealth(int health):
        requires:
            health >= 0
        ensures:
            getHealth() == health

    void resetHealth():
        ensures:
            getHealth() == getStartingHealth()

    int takeDamage(int damage):
        takes incoming damage and subtracts it from health until health == 0 and
        returns overkill amount
        requires:
            damage >= 0
        ensures:
            health after = max(0, health before - damage)
            returns max(0, damage - health before)

    void draw(int x, int y) const:
        draws the card back (by enhancement), then the front (rank and suit)
        with the top-left corner at (x, y)
*/

enum class Suit {Clubs, Hearts, Diamonds, Spades};
enum class Enhancement {None, Stone, Glass, Gold};
enum class Edition {None, Foil, Holographic, Polychrome};

class Card {
    public:
        explicit Card(int rank, Suit suit = Suit::Clubs, Enhancement enhancement = Enhancement::None, Edition edition = Edition::None);
        Card();
        bool isNull() const;
        void resetHealth();
        void draw(int x, int y) const;
        int takeDamage(int damage);

        int getAttack() const;
        int getStartingHealth() const;
        int getCost() const;

        int getHealth() const;
        void setHealth(int health);

        int getRank() const;
        void setRank(int rank);

        int getAttackBonus() const;
        void setAttackBonus(int attackBonus);

        int getHealthBonus() const;
        void setHealthBonus(int healthBonus);

        int getCostBonus() const;
        void setCostBonus(int costBonus);

        Edition getEdition() const;
        void setEdition(Edition edition);

        Suit getSuit() const;
        void setSuit(Suit suit);

        Enhancement getEnhancement() const;
        void setEnhancement(Enhancement enhancement);

        int getBudgetCost() const;

        void setSelect(bool selected);
    private:
        bool isNull_;
        int rank_;
        Suit suit_;
        int health_;
        int attackBonus_;
        int healthBonus_;
        int costBonus_;
        Edition edition_;
        Enhancement enhancement_;
        int costWithEnhancement(Enhancement e) const;
        bool selected_;

};

#endif