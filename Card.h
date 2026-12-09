#ifndef CARD_H
#define CARD_H

// Suit enum class, holds every suit a card can be
enum class Suit {Clubs, Hearts, Diamonds, Spades};
// Enhancement enum class, holds every type of enhancement a card can be
enum class Enhancement {None, Stone, Glass, Gold};
// Edition enum class, holds editions/seals that a card can be
enum class Edition {None, Foil, Holographic, Polychrome};

/*
Card (class)
Author: Tyler

Playing card class. Stores rank, suit, enhancement, edition, permanent
upgrade bonuses, and current health. Attack, starting health, and cost are
not stored; they are computed every time from the formula below, so
enhancements, editions, suits, and ranks can be swapped or undone without
losing upgrades. Also has rendering functionality with FEHImages. Uses two
separate constructors, one explicit (prevents accidentally making a card without
calling the constructor), and one default, which creates a "null card", a placeholder
used in many other classes, so that Card vectors and arrays can be initialized without
individually initializing each Card inside. Null cards are not meant to be used as
normal cards, and will throw errors if used in many other functions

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

Suit abilities (Spades multi-hit, Hearts healing, Diamonds energy investment) and
Gold effects are handled by the combat and reward code

Sources:
    https://en.cppreference.com/cpp/language/explicit
    https://en.cppreference.com/cpp/header/stdexcept
    https://u.osu.edu/fehproteus/programming-syntax/image/
    https://cplusplus.com/reference/string/string/
*/
class Card {
public:
    /*
    explicit Constructor, initializes a card either using just its rank, (where the card will default its suit,
    enhancement, and edition to Clubs, None, None), or using its rank, suit, enhancement, and edition.
    */
    explicit Card(int rank, Suit suit = Suit::Clubs, Enhancement enhancement = Enhancement::None, Edition edition = Edition::None);
    /*
    "Null card" constructor, sets isNull_ = true, and is a placeholder used when a vector/array needs
    a placeholder empty card
    */
    Card();
    // returns isNull_
    bool isNull() const;
    // ensures health_ = getStartingHealth()
    void resetHealth();
    /*
    Renders the back of a card from its enhancement, the suit and rank, then any edition if it has one.
    Special highlight is rendered if selected_ == true
    Draws a red number for the attack in the bottom left, a green number for current health in bottom right,
    and a blue number in the top left for cost
    Draws the top left corner of the BACK OF THE CARD at (x, y), everything else is drawn relative
    */
    void draw(int x, int y) const;
    /*
    Subtracts damage from health_, health capped to 0
    returns overkill damage (damage - health > 0 ? damage - health : 0)
    Requires:
        damage >= 0
    throws std::invalid_argument if requires clause is not met
    */
    int takeDamage(int damage);
    /*
    returns attack, as calculated from the card attributes and the attack stat
    formula given in the Card.h documentation
    */
    int getAttack() const;
    /*
    returns starting health, as calculated from the card attributes and the 
    starting health stat formula given in the Card.h documentation
    */
    int getStartingHealth() const;
    /*
    returns cost, as calculated from the card attributes and the cost stat
    formula given in the Card.h documentation
    */
    int getCost() const;
    // returns health_
    int getHealth() const;
    // ensures health_ = setHealth
    void setHealth(int health);
    // returns rank_
    int getRank() const;
    // ensures rank_ = rank
    void setRank(int rank);
    // returns attackBonus_
    int getAttackBonus() const;
    // ensures attackBonus_ = attackBonus
    void setAttackBonus(int attackBonus);
    // returns healthBonus_
    int getHealthBonus() const;
    // ensures healthBonus_ = healthBonus
    void setHealthBonus(int healthBonus);
    // returns costBonus_
    int getCostBonus() const;
    // ensures costBonus_ = costBonus
    void setCostBonus(int costBonus);
    // returns edition_
    Edition getEdition() const;
    // ensures edition_ = edition
    void setEdition(Edition edition);
    // returns suit_
    Suit getSuit() const;
    // ensures suit_ = suit
    void setSuit(Suit suit);
    // returns enhancement_
    Enhancement getEnhancement() const;
    // ensures enhancement_ = enhancement
    void setEnhancement(Enhancement enhancement);
    /*
    returns how much enemy budget (or pack value) this card is worth.
    Used by RandCardGen and Enemy to choose cards that fit a budget.
    formula:
        hits = 3 if Spades, else 1
        discount = base cost of rank - cost (Stone's cost change ignored;
                   includes edition discounts and cost bonus; negative if
                   the card costs more than its base, e.g. Spades)
        value = 2 * hits * getAttack() + getStartingHealth() - 2 * discount
        value += 2 if Hearts or Diamonds (ability bonus)
    requires: this is not a null card
    ensures: returns max(1, value)
    throws std::logic_error if requires clause is violated
    */
    int getBudgetCost() const;
    // ensures selected_ = selected
    void setSelect(bool selected);
    bool getSelect() const;
    // ensures greyout_ = greyout
    void setGreyout(bool greyout);
private:
    // bool indicating if a card is a null card
    bool isNull_;
    // holds rank (A = 1, K = 13) [1, 13]
    int rank_;
    // holds suit
    Suit suit_;
    // holds current health
    int health_;
    // holds attackBonus
    int attackBonus_;
    // holds (starting)healthBonus
    int healthBonus_;
    // holds costBonus
    int costBonus_;
    // holds card edition
    Edition edition_;
    // hold card enhancement
    Enhancement enhancement_;
    // helper function used for card cost, used for determining if a card is stone in getBudgetCost()
    int costWithEnhancement(Enhancement e) const;
    // used in draw(x, y) to indicate if a highlight border should be drawn around this card
    bool selected_;
    // used in draw(x, y) to indicate if a greyout cover should be drawn on this card
    bool greyout_;
};

#endif