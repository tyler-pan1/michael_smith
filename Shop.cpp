#include "Shop.h"
#include "RandomUtil.h"
#include <stdexcept>
#include "FEHImages.h"
#include "Gui.h"
#include <string>
namespace {

const float MODIFIER_FACTOR_PER_MATCH = 0.20f;
const int BASE_REROLL_COST = 3;
const int REROLL_COST_PER_REROLL = 2;

const int COUNT_PLAYER_UPGRADES = 3;
const int STARTING_BASE_ENERGY_UP_COST = 9;
const int STARTING_ENERGY_PER_ROUND_UP_COST = 16;
const int STARTING_HAND_SIZE_COST = 10;

const int BASE_ENERGY_UP_COST_PER_PURCHASE = 3;
const int ENERGY_PER_ROUND_UP_COST_PER_PURCHASE = 4;
const int HAND_SIZE_COST_PER_PURCHASE = 5;


const int COUNT_PACK_TYPES = 2;
const int CARD_PACK_COST = 6;
const int UPGRADE_PACK_COST = 6;

const int BASE_BUDGET = 16;
const int BUDGET_PER_MATCH = 3;

const int SHOP_SLOTS = 3;

const int packImgCoords[2][2] = {
    {154, 60},
    {238, 60},
};

const int packPriceCoords[2][2] = {
    {204, 176},
    {288, 176},
};

const int PACK_SLOT_COORDS[3][2] = {
    {47, 26}, // farthest left
    {137, 26},
    {226, 26}, // farthest right
};

const int permanentImgCoords[2] = {38, 50};

const int permanentPriceCoords[2] = {88, 168};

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
    6,  // SuitChange
};

} // namespace end

Shop::Shop(int matchNumber, PermanentUpgradePurchases p) : matchNumber_(matchNumber), items_(SHOP_SLOTS),
generator_(1 + (matchNumber - 1) * MODIFIER_FACTOR_PER_MATCH),
rerollCost_(BASE_REROLL_COST), selectedUpgrade_(-1), p_(p) {

    int roll = COUNT_PACK_TYPES + RandomUtil::randIntRange(0, COUNT_PLAYER_UPGRADES - 1);
    ShopItemType s = static_cast<ShopItemType>(roll); // order of the enum matters, put the player upgrades after packs
    items_.at(0) = {s, getPrice(s), false, -1};
    restockPacks();
}

const std::vector<ShopItem>& Shop::getItems() const {
    return items_;
}

void Shop::restockPacks() {
    for (int i = 1; i < SHOP_SLOTS; i++) {
        int roll = RandomUtil::randIntRange(0, COUNT_PACK_TYPES - 1);
        ShopItemType s = static_cast<ShopItemType>(roll);
        int design = RandomUtil::randIntRange(0, 2);
        items_.at(i) = {s, getPrice(s), false, design};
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
            drawCardPack(packImgCoords[i-1][0], packImgCoords[i-1][1], item.design);
            // Also write the cost
            gui.writeNumber(item.price, "gui_", packPriceCoords[i-1], packPriceCoords[i-1], 5, 1, 1);
        } 
        else if (item.type == ShopItemType::UpgradePack) {
            drawUpgradePack(packImgCoords[i-1][0], packImgCoords[i-1][1], item.design);
            // write price
            gui.writeNumber(item.price, "gui_", packPriceCoords[i-1], packPriceCoords[i-1], 5, 1, 1);

        }
        if (item.sold == true){
            FEHImage soldStamp;
            soldStamp.Open("img/sold.png");
            soldStamp.Draw(packImgCoords[i-1][0], packImgCoords[i-1][1]);
            soldStamp.Close();
        }
    }
}


void Shop::renderPermanentUpgrade() const
{
    ShopItem item;
    Gui gui;
    // assume it's the first item in the shop
    item = items_.at(0);

    // check its type
    switch (item.type)
    {
    case ShopItemType::BaseEnergyUp:
        // draw base-energy increase upgrade
        drawUpgradePermanent(permanentImgCoords[0], permanentImgCoords[1], "base_energy");
        if (item.sold == true){
            FEHImage soldStamp;
            soldStamp.Open("img/sold.png");
            soldStamp.Draw(permanentImgCoords[0], permanentImgCoords[1]);
            soldStamp.Close();
        }
        break;
    case ShopItemType::HandSize:
        // If it's an upgrade pack, do the same (just change the design)
        drawUpgradePermanent(permanentImgCoords[0], permanentImgCoords[1], "hand_size");
        if (item.sold == true){
            FEHImage soldStamp;
            soldStamp.Open("img/sold.png");
            soldStamp.Draw(permanentImgCoords[0], permanentImgCoords[1]);
            soldStamp.Close();
        }
        break;
    case ShopItemType::EnergyPerRoundUp:
        // If it's an upgrade pack, do the same (just change the design)
        drawUpgradePermanent(permanentImgCoords[0], permanentImgCoords[1], "round_energy");
        if (item.sold == true){
            FEHImage soldStamp;
            soldStamp.Open("img/sold.png");
            soldStamp.Draw(permanentImgCoords[0], permanentImgCoords[1]);
            soldStamp.Close();
        }
        break;
    default:
        break;
    }
    // write price    
    gui.writeNumber(item.price, "gui_", permanentPriceCoords, permanentPriceCoords, 5, 1, 1);
}

void Shop::renderCardSelection(ShopItemType itemType) const
{
    // printf("renderingBackground\n");
    FEHImage overlay;
    overlay.Open("img/menu_packs.png");
    overlay.Draw(0, 0);
    overlay.Close();
    
    if (itemType == ShopItemType::CardPack){
        for (int i = 0; i<packCards_.size(); i++){
            packCards_[i].draw(PACK_SLOT_COORDS[i][0]+(48/2), PACK_SLOT_COORDS[i][1]+(75/2));
        }
    } else if (itemType == ShopItemType::UpgradePack){
        Match match(0);
        match.setHand(hand_);
        match.renderHand();
        for (int i = 0; i<packUpgrades_.size(); i++){
            UpgradeType upType = packUpgrades_.at(i);
            FEHImage upgradeCard, upgradeText;
            switch (upType){
                case UpgradeType::HealthUp:
                    upgradeCard.Open("img/upgrade_temp_health.png");
                    upgradeText.Open("img/upgrade_temp_health_text.png");
                    upgradeCard.Draw(PACK_SLOT_COORDS[i][0], PACK_SLOT_COORDS[i][1]);
                    upgradeText.Draw(PACK_SLOT_COORDS[i][0]-21, PACK_SLOT_COORDS[i][1]+2);
                    upgradeCard.Close();
                    upgradeText.Close();
                
                    break;
                case UpgradeType::AttackUp:
                    upgradeCard.Open("img/upgrade_temp_damage.png");
                    upgradeText.Open("img/upgrade_temp_damage_text.png");
                    upgradeCard.Draw(PACK_SLOT_COORDS[i][0], PACK_SLOT_COORDS[i][1]);
                    upgradeText.Draw(PACK_SLOT_COORDS[i][0]-21, PACK_SLOT_COORDS[i][1]+2);
                    upgradeCard.Close();
                    upgradeText.Close();
                    break;
                case UpgradeType::CostDown:
                    upgradeCard.Open("img/upgrade_temp_energy.png");
                    upgradeText.Open("img/upgrade_temp_energy_text.png");
                    upgradeCard.Draw(PACK_SLOT_COORDS[i][0], PACK_SLOT_COORDS[i][1]);
                    upgradeText.Draw(PACK_SLOT_COORDS[i][0]-21, PACK_SLOT_COORDS[i][1]+2);
                    upgradeCard.Close();
                    upgradeText.Close();
                    break;
                case UpgradeType::RankUp:
                    upgradeCard.Open("img/upgrade_temp_rankup.png");
                    upgradeText.Open("img/upgrade_temp_rankup_text.png");
                    upgradeCard.Draw(PACK_SLOT_COORDS[i][0], PACK_SLOT_COORDS[i][1]);
                    upgradeText.Draw(PACK_SLOT_COORDS[i][0]-21, PACK_SLOT_COORDS[i][1]+2);
                    upgradeCard.Close();
                    upgradeText.Close();
                    break;
                case UpgradeType::RankDown:
                    upgradeCard.Open("img/upgrade_temp_rankdown.png");
                    upgradeText.Open("img/upgrade_temp_rankdown_text.png");
                    upgradeCard.Draw(PACK_SLOT_COORDS[i][0], PACK_SLOT_COORDS[i][1]);
                    upgradeText.Draw(PACK_SLOT_COORDS[i][0]-21, PACK_SLOT_COORDS[i][1]+2);
                    upgradeCard.Close();
                    upgradeText.Close();
                    break;
                case UpgradeType::Chaos:
                    upgradeCard.Open("img/upgrade_temp_chaos.png");
                    upgradeText.Open("img/upgrade_temp_chaos_text.png");
                    upgradeCard.Draw(PACK_SLOT_COORDS[i][0], PACK_SLOT_COORDS[i][1]);
                    upgradeText.Draw(PACK_SLOT_COORDS[i][0]-21, PACK_SLOT_COORDS[i][1]+2);
                    upgradeCard.Close();
                    upgradeText.Close();
                    break;
                case UpgradeType::MakeStone:
                    upgradeCard.Open("img/upgrade_temp_enhance_stone.png");
                    upgradeText.Open("img/upgrade_temp_enhance_stone_text.png");
                    upgradeCard.Draw(PACK_SLOT_COORDS[i][0], PACK_SLOT_COORDS[i][1]);
                    upgradeText.Draw(PACK_SLOT_COORDS[i][0]-21, PACK_SLOT_COORDS[i][1]+2);
                    upgradeCard.Close();
                    upgradeText.Close();
                    break;
                case UpgradeType::MakeGlass:
                    upgradeCard.Open("img/upgrade_temp_enhance_glass.png");
                    upgradeText.Open("img/upgrade_temp_enhance_glass_text.png");
                    upgradeCard.Draw(PACK_SLOT_COORDS[i][0], PACK_SLOT_COORDS[i][1]);
                    upgradeText.Draw(PACK_SLOT_COORDS[i][0]-21, PACK_SLOT_COORDS[i][1]+2);
                    upgradeCard.Close();
                    upgradeText.Close();
                    break;
                case UpgradeType::MakeGold:
                    upgradeCard.Open("img/upgrade_temp_enhance_gold.png");
                    upgradeText.Open("img/upgrade_temp_enhance_gold_text.png");
                    upgradeCard.Draw(PACK_SLOT_COORDS[i][0], PACK_SLOT_COORDS[i][1]);
                    upgradeText.Draw(PACK_SLOT_COORDS[i][0]-21, PACK_SLOT_COORDS[i][1]+2);
                    upgradeCard.Close();
                    upgradeText.Close();
                    break;
                case UpgradeType::RandomEdition:
                    upgradeCard.Open("img/upgrade_temp_seal.png");
                    upgradeText.Open("img/upgrade_temp_seal_text.png");
                    upgradeCard.Draw(PACK_SLOT_COORDS[i][0], PACK_SLOT_COORDS[i][1]);
                    upgradeText.Draw(PACK_SLOT_COORDS[i][0]-21, PACK_SLOT_COORDS[i][1]+2);
                    upgradeCard.Close();
                    upgradeText.Close();
                    break;
                case UpgradeType::Delete:
                    upgradeCard.Open("img/upgrade_temp_delete.png");
                    upgradeText.Open("img/upgrade_temp_delete_text.png");
                    upgradeCard.Draw(PACK_SLOT_COORDS[i][0], PACK_SLOT_COORDS[i][1]);
                    upgradeText.Draw(PACK_SLOT_COORDS[i][0]-21, PACK_SLOT_COORDS[i][1]+2);
                    upgradeCard.Close();
                    upgradeText.Close();
                    break;
                case UpgradeType::SuitChange:
                    upgradeCard.Open("img/upgrade_temp_suit.png");
                    upgradeText.Open("img/upgrade_temp_suit_text.png");
                    upgradeCard.Draw(PACK_SLOT_COORDS[i][0], PACK_SLOT_COORDS[i][1]);
                    upgradeText.Draw(PACK_SLOT_COORDS[i][0]-21, PACK_SLOT_COORDS[i][1]+2);
                    upgradeCard.Close();
                    upgradeText.Close();
                    break;
                default:
                    break;
            }
            if (selectedUpgrade_ == i) {
                FEHImage highlight;
                highlight.Open("img/upgrade_highlight.png");
                highlight.Draw(PACK_SLOT_COORDS[i][0]-2, PACK_SLOT_COORDS[i][1]-2);
                highlight.Close();
            }
        }
    }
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
        return STARTING_BASE_ENERGY_UP_COST + BASE_ENERGY_UP_COST_PER_PURCHASE * p_.baseEnergy;
    }
    case ShopItemType::EnergyPerRoundUp: {
        return STARTING_ENERGY_PER_ROUND_UP_COST + ENERGY_PER_ROUND_UP_COST_PER_PURCHASE * p_.energyPerRound;
    }
    case ShopItemType::HandSize: {
        return STARTING_HAND_SIZE_COST + HAND_SIZE_COST_PER_PURCHASE * p_.handSize;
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
    return index < SHOP_SLOTS && index >= 0 && player.getCoins() >= items_.at(index).price && !items_.at(index).sold;
}

bool Shop::buy(int index, Player& player) {
    if (canBuy(index, player)) {
        // printf("BUY SUCCESS!\n");
        ShopItem& s = items_.at(index);
        s.sold = true;
        player.addCoins(-s.price);
        switch (s.type)
        {
        case ShopItemType::BaseEnergyUp:
            // printf("basenergyup\n");
            player.setStartingEnergy(player.getStartingEnergy() + 1);
            break;
        case ShopItemType::EnergyPerRoundUp:
            // printf("roundup\n");
            player.setEnergyPerRound(player.getEnergyPerRound() + 1);
            break;
        case ShopItemType::HandSize:
            // printf("handsize\n");
            player.setHandSize(player.getHandSize() + 1);
            break;
        case ShopItemType::CardPack:
            // printf("cardpack\n");
            openCardPack();
            break;
        case ShopItemType::UpgradePack:
            // printf("upgradepack\n");
            openUpgradePack(player);
            break;
        default:
            throw std::logic_error("unknown shop item");
        }
        return true;
    }
    else {
        // printf("BUY FAIL!\n");
        return false;
    }
}

std::vector<Card> Shop::openCardPack() {
    // printf("open cardpack\n");

    hand_.clear();
    packUpgrades_.clear();
    packCards_.clear();
    selectedUpgrade_ = -1;
    int max = BASE_BUDGET + (matchNumber_ - 1) * BUDGET_PER_MATCH;
    for (int i = 0; i < 3; i ++) {
        packCards_.push_back(generator_.generateCard(max/6, max));
    }
    return packCards_;
}

std::vector<UpgradeType> Shop::openUpgradePack(Player& player) {
    
    // printf("open upgrade pack\n");
    packCards_.clear();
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

void Shop::closePack() {
    player.getDeck().append(hand_);
    hand_.clear();
    packCards_.clear();
    packUpgrades_.clear();
    selectedUpgrade_ = -1;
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
        greyoutCards();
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
        resetGreyoutCards();
        return true;
    }
    else {
        return false;
    }
}

void Shop::renderShop(const Player& player, GameState gameState, ShopItemType itemType) const
{
    Gui gui;
    LCD.Clear();
    FEHImage background;
    background.Open("img/menu_shop.png");
    background.Draw(0, 0);
    background.Close();

    // render money
    gui.writeNumber(player.getCoins(), "gui_", playerMoneyCoords, playerMoneyCoords, 5, 1, 1);
    
    // render reroll cost
    gui.writeNumber(rerollCost_, "gui_", rerollCostCoords, rerollCostCoords, 5, 1, 1);
    
    // render packs
    renderPacks();

    // render perm-upgrade
    renderPermanentUpgrade();

    if (gameState == GameState::PACK){
        renderCardSelection(itemType);
    }
}

void Shop::drawCardPack(int x, int y, int design) const
{
    static FEHImage packImage;
    std::string filePath = std::string("img/pack_card_") + std::to_string(design)
                    + std::string(".png");
    packImage.Open(filePath.c_str());
    packImage.Draw(x, y);
    packImage.Close();
}

void Shop::drawUpgradePack(int x, int y, int design) const
{
    static FEHImage packImage;
    std::string filePath = std::string("img/pack_upgrade_") + std::to_string(design)
                    + std::string(".png");
    packImage.Open(filePath.c_str());
    packImage.Draw(x, y);
    packImage.Close();
}

void Shop::drawUpgradePermanent(int x, int y, std::string design) const
{
    static FEHImage packImage;
    std::string filePath = std::string("img/permanent_upgrade_") + design
                    + std::string(".png");
    packImage.Open(filePath.c_str());
    packImage.Draw(x, y);
    packImage.Close();
}

void Shop::greyoutCards() {
    for (int i = 0; i < static_cast<int>(hand_.size()); i++) {
        hand_.at(i).setGreyout(!Upgrade::canApply(packUpgrades_.at(selectedUpgrade_), hand_.at(i)));
    }
}

void Shop::resetGreyoutCards() {
    for (int i = 0; i < static_cast<int>(hand_.size()); i++) {
        hand_.at(i).setGreyout(false);
    }
}