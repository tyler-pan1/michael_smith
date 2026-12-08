#ifndef SHOP_H
#define SHOP_H
#include <vector>
#include "RandCardGen.h"
#include "Card.h"
#include "Player.h"
#include "Upgrade.h"
#include <string>
#include "Gui.h"

// Enum class holding all current things able to be purchased in the shop
enum class ShopItemType {CardPack, UpgradePack, BaseEnergyUp, EnergyPerRoundUp, HandSize};

// struct for organizing one complete shop item, its type, price, if its sold, and its design (multiple packs look the same)
struct ShopItem {
    ShopItemType type;
    int price;
    bool sold;
    int design; // -1 for no design
};

/*
Shop (class)
Author: Tyler (wrote function unless specified)

Holds everything needed to use the shop in game, including
rendering, pack buying, permanent upgrade buying, and
selecting logic. New shop object is instantiated every match.
All variables in SCREAMING_SNAKE_CASE in this documentation
can be assumed to be constants declared in Shop.cpp.

Sources:
    https://en.cppreference.com/cpp/header/stdexcept
    https://u.osu.edu/fehproteus/programming-syntax/image/
    https://cplusplus.com/reference/string/string/
*/
class Shop {
public:
    /*
    Shop Constructor. Initializes matchNumber_ to matchNumber,
    items to a size 3 vector, instantiated generator_,
    generator_(mf), where mf = 1 + (matchNumber - 1) * MODIFIER_FACTOR_PER_MATCH,
    rerollCost_ to BASE_REROLL_COST, selectedUpgrade_ to -1, and p_ to p.
    Also rolls a random permanent upgrade and populates items.at(0) with it
    */
    Shop(int matchNumber, PermanentUpgradePurchases p);
    // returns read-only reference to items_
    const std::vector<ShopItem>& getItems() const;
    // returns rerollCost_
    int getRerollCost() const;
    /*
    Parameter: player: the player reference, from which the cost of the reroll is subtracted
    if player.getCoins() >= rerollCost_, call restockPacks(), subtract reroll cost from player
    coins, and return true.
    return false otherwise.
    */
    bool reroll(Player& player);
    /*
    Parameters:
        index: index of shop item, attempting to be bought
        player: player reference from which to compare coins from
    returns true if player.getCoins() >= items_.at(index).price,
    and the index is within [0, SHOP_SLOTS),
    and !items_.at(index).sold.
    returns false otherwise
    */
    bool canBuy(int index, const Player& player) const;
    /*
    Parameters:
        index: index of shop item, attempting to be bought
        player: player reference from which to subtract coins from
                and apply permanent upgrades to
    if canBuy(index, player) == true,
    sets items_.at(index).sold = true
    calls player.addCoins(-s.price)
    compares items_.at(index).type, and if it is a permanent upgrade,
    will immediately increase the respective stat on player.
    if it is a pack, will call the openPack function associated with the
    pack
    */
    bool buy(int index, Player& player);

    /*
    Clears and populates packCards_ using generator_
    Formulas:
        max = BASE_BUDGET + (matchNumber_ - 1) * BUDGET_PER_MATCH
        min = max/6
    uses generator_.generateCard(min, max) and saves the card to a vector,
    repeats 3 times and returns the vector of cards as well as saving it
    in packCards_
    */
    std::vector<Card> openCardPack();
    /*
    Clears and populates packUpgrades_ with different weights, UPGRADE_WEIGHTS
    Parameter: player: player reference from which to draw cards from
    Uses RandomUtil::pickWeightedIndex with UPGRADE_WEIGHTS, a constant
    int array with weights of index i matching to the enum class UpgradeType[i].
    Repeats this 3 times, populates packUpgrades_ with upgrades and returns packUpgrades_
    */
    std::vector<UpgradeType> openUpgradePack(Player& player);
    /*
    Appends hand_ to player.getDeck() and 
    resets all temporary pack variables to default state:
    hand_, packCards_, packUpgrades_, selectedUpgrade_.
    */
    void closePack();
    /*
    Author: Josh
    Picks card packCards_.at(i) and adds it to player deck
    */    
    bool chooseCard(int i, Player& player);

    /*
    Author: Josh
    Selects an upgrade from the currently opened upgrade pack and stores it for application.
    Parameters:
        i: Index of the selected upgrade in packUpgrades_.
    Returns:
        true if the upgrade is successfully selected, false otherwise.
    Requires:
        0 <= i < packUpgrades_.size()
    */
    bool selectUpgrade(int i);

    /*
    Utilizes Upgrade namespace functions to check if upgrade, upgradePack_.at(selectedUpgrade_),
    can be applied to hand.at(i).
    If it can be applied, it will be applied to the card. The Delete UpgradeType instead erases the
    selected card from the hand, and isn't directly applied to the selected card.
    Resets packUpgrades_ and selectedUpgrade_ as well as calling resetGreyoutCards
    */
    bool applyToCard(int i);

    /*
    Author: Josh
    Renders the appropriate shop background and items.
    Parameters:
        player: Player whose current resources and information are displayed.
        gameState: Current GUI state, used to determine which shop-related 
        screen should be rendered.
        itemType: Type of shop item being displayed or interacted with.

    */
    void renderShop(const Player& player, GameState gameState, ShopItemType itemType) const;

    /*
    Author: Josh
    Draws a card pack at the specified coordinates.
    Parameters:
        x: X-coordinate of the top-left corner of the pack.
        y: Y-coordinate of the top-left corner of the pack.
        design: Design number identifying which pack appearance to render.
    */
    void drawCardPack(int x, int y, int design) const;

    /*
    Author: Josh
    Draws an upgrade pack at the specified screen coordinates.
    Parameters:
        x: X-coordinate of the top-left corner of the pack.
        y: Y-coordinate of the top-left corner of the pack.
        design: Design number identifying which pack appearance to render.
    */
    void drawUpgradePack(int x, int y, int design) const;

    /*
    Author: Josh
    Draws a permanent upgrade at the specified screen coordinates.
    Parameters:
        x: X-coordinate of the top-left corner of the upgrade.
        y: Y-coordinate of the top-left corner of the upgrade.
        design: String identifying which permanent upgrade appearance to render.
    */
    void drawUpgradePermanent(int x, int y, std::string design) const;
private:
    /*
    returns the price of associated with s, using constants declared in Shop.cpp
    and increases price of permanent player upgrades linearly depending on
    how many times they have been bought before.
    */
    int getPrice(ShopItemType s) const;
    /*
    Randomly rolls each of the pack shop slots, with an equal chance to get
    a card pack and upgrade pack for each shop slot. Also rolls a random design on each
    */
    void restockPacks();

    // holds all shop items
    std::vector<ShopItem> items_;
    // hand used in upgrade packs for card selection
    std::vector<Card> hand_;
    // card selection that populates from opening a card pack
    std::vector<Card> packCards_;
    // upgrade selection that populates from opening a upgrade pack
    std::vector<UpgradeType> packUpgrades_;

    // index of selected upgrade in packUpgrades_
    int selectedUpgrade_;

    // match number which is used to increase budget and modifier factor for the card generator
    int matchNumber_;
    // instance of RandCardGen, initalized in the constructor
    RandCardGen generator_;
    // cost for player to reroll the shop
    int rerollCost_;

    /*
    Author: Josh
    Renders the packs to the screen
    */
    void renderPacks() const;
    /*
    Author: Josh
    enders the permanent upgrade to the screen
    */
    void renderPermanentUpgrade() const;
    /*
    Author: Josh
    Renders the selection screen for either cards or ugprades in a pack
    */
    void renderCardSelection(ShopItemType itemType) const;

    /*
    Loops through hand_, checking if the currently selected upgrade is able to be applied to each.
    If it can be applied, setGrayout(false) on the card,
    otherwise, setGrayout(true).
    Card rendering handles the actual grey out visual
    */
    void greyoutCards();
    /*
    Loops through hand_, calling setGrayout(false) on all cards in the vector
    */
    void resetGreyoutCards();

    // previous permanent upgrade purchases, used to increase cost every time one is bought
    PermanentUpgradePurchases p_;
};

#endif