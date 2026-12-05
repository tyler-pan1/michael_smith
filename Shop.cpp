#include "Shop.h"
#include "RandomUtil.h"
#include <stdexcept>
#include "FEHimages.h"
#include "Gui.h"
#include <string>
namespace {

const float MODIFIER_FACTOR_PER_MATCH = 0.20f;
const int BASE_REROLL_COST = 3;
const int REROLL_COST_PER_REROLL = 2;

const int COUNT_PLAYER_UPGRADES = 3;
const int BASE_ENERGY_UP_COST = 8;
const int ENERGY_PER_ROUND_UP_COST = 15;
const int HAND_SIZE_COST = 10;

const int COUNT_PACK_TYPES = 2;
const int CARD_PACK_COST = 6;
const int UPGRADE_PACK_COST = 6;

const int BASE_BUDGET = 16;
const int BUDGET_PER_MATCH = 2;

const int SHOP_SLOTS = 3;

const int packImgCoords[2][2] = {
    {154, 60},
    {238, 60},
};

const int packPriceCoords[2][2] = {
    {204, 176},
    {288, 176},
};

const int permanentImgCoords[2] = {38, 50};

const int permanentPriceCoords[2] = {88, 169};

const int playerMoneyCoords[2] = {302, 12};

const int rerollCostCoords[2] = {285, 210};

const std::vector<int> UPGRADE_WEIGHTS = {
    12, // HealthUp
    5,  // AttackUp
    3,  // CostDown
    6,  // RankUp
    6,  // RankDown
    3,  // Chaos
    5,  // MakeStone
    5,  // MakeGlass
    5,  // MakeGold
    1,  // RandomEdition
    4,  // Delete
};

} // namespace end

Shop::Shop(int matchNumber) : matchNumber_(matchNumber), items_(SHOP_SLOTS),
generator_(1 + (matchNumber - 1) * MODIFIER_FACTOR_PER_MATCH),
rerollCost_(BASE_REROLL_COST), selectedUpgrade_(-1) {

    int roll = COUNT_PACK_TYPES + RandomUtil::randIntRange(0, COUNT_PLAYER_UPGRADES - 1);
    ShopItemType s = static_cast<ShopItemType>(roll); // order of the enum matters, put the player upgrades after packs
    items_.at(0) = {s, getPrice(s), false};
    restockPacks();
}

const std::vector<ShopItem>& Shop::getItems() const {
    return items_;
}

void Shop::restockPacks() {
    for (int i = 1; i < SHOP_SLOTS; i++) {
        int roll = RandomUtil::randIntRange(0, COUNT_PACK_TYPES - 1);
        ShopItemType s = static_cast<ShopItemType>(roll);
        items_.at(i) = {s, getPrice(s), false};
    }
}

void Shop::renderPacks() const
{
    ShopItem item;
    Gui gui;
    // iterate through all pack slots (all shop items EXCLUDING the first)
    for (int i = 1; i < SHOP_SLOTS; i++) {
        // get the item
        item = items_.at(i);

        // check its type
        if (item.type == ShopItemType::CardPack){
            // if it's a card pack, pick a random design and generate it at the i-th (minus 1) index
            int designType = RandomUtil::randIntRange(0, 2);
            drawCardPack(packImgCoords[i-1][0], packImgCoords[i-1][1], designType);
            // Also write the cost
            gui.writeNumber(item.price, "gui_", packPriceCoords[i-1], 5, 1, 1);
        } else if (item.type == ShopItemType::UpgradePack) {
            // If it's an upgrade pack, do the same (just change the design)
            int designType = RandomUtil::randIntRange(0, 2);
            drawUpgradePack(packImgCoords[i-1][0], packImgCoords[i-1][1], designType);
            // write price
            gui.writeNumber(item.price, "gui_", packPriceCoords[i-1], 5, 1, 1);

        }
    }
}


void Shop::renderpermanentUpgrade() const
{
    ShopItem item;
    Gui gui;
    // assume it's the first item in the shop
    item = items_.at(0);

    // check its type
    if (item.type == ShopItemType::BaseEnergyUp){
        // draw base-energy increase upgrade
        drawUpgradePermanent(permanentImgCoords[0], permanentImgCoords[1], "base_energy");
        // Also write the cost
        gui.writeNumber(item.price, "gui_", permanentPriceCoords, 5, 1, 1);
    } else if (item.type == ShopItemType::HandSize) {
        // If it's an upgrade pack, do the same (just change the design)
        drawUpgradePermanent(permanentImgCoords[0], permanentImgCoords[1], "hand_size");
        // write price
        gui.writeNumber(item.price, "gui_", permanentPriceCoords, 5, 1, 1);
    } else if (item.type == ShopItemType::EnergyPerRoundUp) {
        // If it's an upgrade pack, do the same (just change the design)
        drawUpgradePermanent(permanentImgCoords[0], permanentImgCoords[1], "round_energy");
        // write price
        gui.writeNumber(item.price, "gui_", permanentPriceCoords, 5, 1, 1);
    }
}

void Shop::renderCardSelection() const
{
    
}

int Shop::getRerollCost() const {
    return rerollCost_;
}

bool Shop::reroll(Player& player) {
    if (player.getCoins() >= rerollCost_) {
        player.addCoins(-rerollCost_);
        restockPacks();
        rerollCost_ += REROLL_COST_PER_REROLL;
        return true;
    }
    else {
        return false;
    }
}

int Shop::getPrice(ShopItemType s) const {
    switch (s)
    {
    case ShopItemType::BaseEnergyUp: {
        return BASE_ENERGY_UP_COST;
    }
    case ShopItemType::EnergyPerRoundUp: {
        return ENERGY_PER_ROUND_UP_COST;
    }
    case ShopItemType::HandSize: {
        return HAND_SIZE_COST;
    }
    case ShopItemType::CardPack: {
        return CARD_PACK_COST;
    }
    case ShopItemType::UpgradePack: {
        return UPGRADE_PACK_COST;
    }
    default:
        throw std::logic_error("unknown shop item");
    }
}

bool Shop::canBuy(int index, const Player& player) const {
    return index < 3 && index >= 0 && player.getCoins() >= items_.at(index).price && !items_.at(index).sold;
}

bool Shop::buy(int index, Player& player) {
    if (canBuy(index, player)) {
        ShopItem& s = items_.at(index);
        s.sold = true;
        player.addCoins(-s.price);
        switch (s.type)
        {
        case ShopItemType::BaseEnergyUp:
            player.setStartingEnergy(player.getStartingEnergy() + 1);
            break;
        case ShopItemType::EnergyPerRoundUp:
            player.setEnergyPerRound(player.getEnergyPerRound() + 1);
            break;
        case ShopItemType::HandSize:
            player.setHandSize(player.getHandSize() + 1);
            break;
        case ShopItemType::CardPack:
            openCardPack();
            break;
        case ShopItemType::UpgradePack:
            openUpgradePack(player);
            break;
        default:
            throw std::logic_error("unknown shop item");
        }
        return true;
    }
    else {
        return false;
    }
}

std::vector<Card> Shop::openCardPack() {
    packCards_.clear();
    int max = BASE_BUDGET + (matchNumber_ - 1) * BUDGET_PER_MATCH;
    for (int i = 0; i < 3; i ++) {
        packCards_.push_back(generator_.generateCard(max/3, max));
    }
    return packCards_;
}
std::vector<UpgradeType> Shop::openUpgradePack(Player& player) {
    packUpgrades_.clear();
    selectedUpgrade_ = -1;
    std::vector<int> w = UPGRADE_WEIGHTS;
    for (int i = 0; i < 3; i++) {
        int pick = RandomUtil::pickWeightedIndex(w);
        packUpgrades_.push_back(static_cast<UpgradeType>(pick));
        w.at(pick) = 0;
    }
    hand_ = player.getDeck().drawHand(player.getHandSize());
    return packUpgrades_;
}

void Shop::closePack(Player& player) {
    for (const Card& c : hand_) {
        player.getDeck().add(c);
    }
    hand_.clear();
    packCards_.clear();
    packUpgrades_.clear();
}

bool Shop::chooseCard(int i, Player& player) {
    if (i >= 0 && i < static_cast<int>(packCards_.size())) {
        player.getDeck().add(packCards_.at(i));
        packCards_.clear(); 
        return true;
    }
    else {
        return false;
    }
}

bool Shop::selectUpgrade(int i) {
    if (i >= 0 && i < static_cast<int>(packUpgrades_.size())) {
        selectedUpgrade_ = i;
        return true;
    }
    else {
        return false;
    }
}

bool Shop::applyToCard(int i) {
    if (selectedUpgrade_ < 0) return false;
    if (i >= 0 && i < static_cast<int>(hand_.size()) && Upgrade::canApply(packUpgrades_.at(selectedUpgrade_), hand_.at(i))) {
        if (packUpgrades_.at(selectedUpgrade_) == UpgradeType::Delete) {
            hand_.erase(hand_.begin() + i);
        }
        else {
            Upgrade::apply(packUpgrades_.at(selectedUpgrade_), hand_.at(i));
        }
        packUpgrades_.clear();
        selectedUpgrade_ = -1;
        return true;
    }
    else {
        return false;
    }
}

void Shop::renderShop() const
{
    Gui gui;
    Player player;
    // render money
    gui.writeNumber(player.getCoins(), "gui_", playerMoneyCoords, 5, 1, 1);
    
    // render reroll cost
    gui.writeNumber(rerollCost_, "gui_", rerollCostCoords, 5, 1, 1);
    
    // render packs
    renderPacks();

    // render perm-upgrade
    renderpermanentUpgrade();
}

void Shop::drawCardPack(int x, int y, int design) const
{
    static FEHImage packImage;
    std::string filePath = std::string("pack_card_") + std::to_string(design).c_str()
                    + std::string(".png");
    packImage.Open(filePath.c_str());
    packImage.Draw(x, y);
    packImage.Close();
}

void Shop::drawUpgradePack(int x, int y, int design) const
{
    static FEHImage packImage;
    std::string filePath = std::string("pack_upgrade_") + std::to_string(design).c_str()
                    + std::string(".png");
    packImage.Open(filePath.c_str());
    packImage.Draw(x, y);
    packImage.Close();
}

void Shop::drawUpgradePermanent(int x, int y, std::string design) const
{
    static FEHImage packImage;
    std::string filePath = std::string("permanent_upgrade_") + design.c_str()
                    + std::string(".png");
    packImage.Open(filePath.c_str());
    packImage.Draw(x, y);
    packImage.Close();
}