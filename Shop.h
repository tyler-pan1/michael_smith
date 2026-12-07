#ifndef SHOP_H
#define SHOP_H
#include <vector>
#include "RandCardGen.h"
#include "Card.h"
#include "Player.h"
#include "Upgrade.h"
#include <string>
#include "Gui.h"

enum class ShopItemType {CardPack, UpgradePack, BaseEnergyUp, EnergyPerRoundUp, HandSize};

struct ShopItem {
    ShopItemType type;
    int price;
    bool sold;
    int design; // -1 for no design
};

class Shop {
    public:
        Shop(int matchNumber, PermanentUpgradePurchases p);
        const std::vector<ShopItem>& getItems() const;
        int getRerollCost() const;
        bool reroll(Player& player);
        bool canBuy(int index, const Player& player) const;
        bool buy(int index, Player& player);

        std::vector<Card> openCardPack();
        std::vector<UpgradeType> openUpgradePack(Player& player);
        void closePack();           
        bool chooseCard(int i, Player& player); 
        bool selectUpgrade(int i);
        bool applyToCard(int i);

        void renderShop(const Player& player, GameState gameState, ShopItemType itemType) const;
        void drawCardPack(int x, int y, int design) const;
        void drawUpgradePack(int x, int y, int design) const;
        void drawUpgradePermanent(int x, int y, std::string design) const;
    private:
        int getPrice(ShopItemType s) const;
        void restockPacks();

        std::vector<ShopItem> items_;
        std::vector<Card> hand_;
        std::vector<Card> packCards_;
        std::vector<UpgradeType> packUpgrades_;

        int selectedUpgrade_;

        int matchNumber_;
        RandCardGen generator_;
        int rerollCost_;

        void renderPacks() const;
        void renderPermanentUpgrade() const;
        void renderCardSelection(ShopItemType itemType) const;

        void greyoutCards();
        void resetGreyoutCards();

        PermanentUpgradePurchases p_;
};

#endif