#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <stdexcept>
#include <fstream>
#include <Windows.h>
#pragma execution_character_set("utf-8")

class Hero {
protected:
    std::string name;
    int hp;
    int maxHp;
    int attackPower;
    int defense;
    bool isDefending;

public:
    Hero(std::string n, int h, int atk, int def) {
        name = n;
        hp = h;
        maxHp = h;
        attackPower = atk;
        defense = def;
        isDefending = false;
    }

    virtual ~Hero() {}

    std::string getName() const { return name; }
    int getHp() const { return hp; }
    int getMaxHp() const { return maxHp; }
    int getAttackPower() const { return attackPower; }
    int getDefense() const { return defense; }
    bool getIsDefending() const { return isDefending; }

    void setDefending(bool value) { isDefending = value; }
    void setHp(int value) { hp = value; }
    bool isAlive() const { return hp > 0; }

    virtual int attack() = 0;
    virtual std::string getClassName() const = 0;

    virtual void takeDamage(int realDamage) {
        if (realDamage < 0) {
            throw std::runtime_error("Урон не может быть отрицательным");
        }
        if (realDamage < 1) {
            realDamage = 1;
        }
        hp = hp - realDamage;
        if (hp < 0) {
            hp = 0;
        }
        std::cout << name << " получает " << realDamage << " урона. HP: " << hp << "/" << maxHp << "\n";
    }

    virtual void print() const {
        std::cout << name << " HP: " << hp << "/" << maxHp << " Атака: " << attackPower << " Защита: " << defense;
    }

    void resetDefending() { isDefending = false; }

    virtual void save(std::ostream& out) const {
        out << getClassName() << "\n";
        out << name << "\n";
        out << hp << "\n";
        out << maxHp << "\n";
        out << attackPower << "\n";
        out << defense << "\n";
        out << isDefending << "\n";
    }

    virtual void load(std::istream& in) {
        std::getline(in, name);
        in >> hp >> maxHp >> attackPower >> defense >> isDefending;
        in.ignore(10000, '\n');
    }
};

class Archer : public Hero {
public:
    Archer(std::string n) : Hero(n, 100, 18, 4) {}

    int attack() override {
        int damage = attackPower;
        std::cout << name << " Атакует. Урон: " << damage << "\n";
        return damage;
    }
    std::string getClassName() const override { return "Лучник"; }
};

class Warrior : public Hero {
public:
    Warrior(std::string n) : Hero(n, 130, 14, 8) {}

    int attack() override {
        int damage = attackPower;
        std::cout << name << " Атакует. Урон: " << damage << "\n";
        return damage;
    }
    std::string getClassName() const override { return "Воин"; }
};

class Mage : public Hero {
public:
    Mage(std::string n) : Hero(n, 85, 22, 4) {}

    int attack() override {
        int damage = attackPower;
        std::cout << name << " Атакует. Урон: " << damage << "\n";
        return damage;
    }

    std::string getClassName() const override { return "Маг"; }
};

std::vector<std::shared_ptr<Hero>> heroes;

int readInt(std::string prompt) {
    int value;
    while (true) {
        std::cout << prompt;
        std::cin >> value;

        if (!std::cin) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Введите число\n";
            continue;
        }
        std::cin.ignore(10000, '\n');
        return value;
    }
}

const std::string SAVE_FILE = "savegame.txt";

void saveGame(std::shared_ptr<Hero> player, std::shared_ptr<Hero> enemy, int round) {
    std::ofstream out(SAVE_FILE);
    if (!out.is_open()) {
        std::cout << "Не удалось открыть файл для сохранения\n";
        return;
    }
    out << round << "\n";
    player->save(out);
    enemy->save(out);
    out.close();
    std::cout << "Игра сохранена в файл " << SAVE_FILE << "\n";
}

bool loadGame(std::shared_ptr<Hero>& player, std::shared_ptr<Hero>& enemy, int& round) {
    std::ifstream in(SAVE_FILE);
    if (!in.is_open()) {
        std::cout << "Файл сохранения не найден\n";
        return false;
    }

    in >> round;
    in.ignore(10000, '\n');

    auto loadHero = [&in]() -> std::shared_ptr<Hero> {
        std::string className;
        std::getline(in, className);

        std::shared_ptr<Hero> h;
        if (className == "Лучник") {
            h = std::make_shared<Archer>("");
        }
        else if (className == "Воин") {
            h = std::make_shared<Warrior>("");
        }
        else if (className == "Маг") {
            h = std::make_shared<Mage>("");
        }
        else {
            return nullptr;
        }

        h->load(in);
        return h;
        };

    player = loadHero();
    enemy = loadHero();

    if (player == nullptr || enemy == nullptr) {
        std::cout << "Ошибка чтения сохранения\n";
        return false;
    }

    std::cout << "Игра загружена. Раунд " << round << "\n";
    return true;
}

std::shared_ptr<Hero> selectHero() {
    std::cout << "\nВЫБОР ГЕРОЯ\n";
    std::cout << "1. Лучник (HP 100, Атака 18, Защита 4)\n";
    std::cout << "2. Воин (HP 130, Атака 14, Защита 8)\n";
    std::cout << "3. Маг (HP 85, Атака 22, Защита 4)\n";

    while (true) {
        int choice = readInt("Выбор: ");

        if (choice == 1) {
            return std::make_shared<Archer>("Лучник");
        }
        else if (choice == 2) {
            return std::make_shared<Warrior>("Воин");
        }
        else if (choice == 3) {
            return std::make_shared<Mage>("Маг");
        }
        else {
            std::cout << "Выберите число\n";
        }
    }
}

std::shared_ptr<Hero> selectEnemy() {
    std::cout << "\nВЫБОР ПРОТИВНИКА\n";
    std::cout << "1. Лучник-враг (HP 100, Атака 18, Защита 4)\n";
    std::cout << "2. Воин-враг (HP 130, Атака 14, Защита 8)\n";
    std::cout << "3. Маг-враг (HP 85, Атака 22, Защита 4)\n";

    while (true) {
        int choice = readInt("Выбор: ");

        if (choice == 1) {
            return std::make_shared<Archer>("Враг-Лучник");
        }
        else if (choice == 2) {
            return std::make_shared<Warrior>("Враг-Воин");
        }
        else if (choice == 3) {
            return std::make_shared<Mage>("Враг-Маг");
        }
        else {
            std::cout << "Выберите число\n";
        }
    }
}

int calcDamage(std::shared_ptr<Hero> attacker, std::shared_ptr<Hero> target) {
    try {
        if (attacker == nullptr || target == nullptr) {
            throw std::runtime_error("Герой не выбран");
        }

        int baseDamage = (*attacker).getAttackPower();
        int targetDefense = (*target).getDefense();

        if ((*attacker).getClassName() == "Маг") {
            targetDefense = targetDefense / 2;
        }

        int realDamage = baseDamage - targetDefense;
        if (realDamage < 1) {
            realDamage = 1;
        }

        if ((*target).getIsDefending()) {
            realDamage = realDamage / 2;
            std::cout << "Защита снизила урон вдвое.\n";
        }
        return realDamage;
    }
    catch (const std::runtime_error& e) {
        std::cout << "Ошибка расчёта урона: " << e.what() << "\n";
        return 1;
    }
}

void battle(std::shared_ptr<Hero> player, std::shared_ptr<Hero> enemy, int& round) {
    std::cout << "\nНачало боя (раунд " << round << ")\n";
    std::cout << "Вы: ";
    player->print();
    std::cout << "\nПротивник: ";
    enemy->print();
    std::cout << "\n\n";

    while (player->isAlive() && enemy->isAlive()) {
        std::cout << "\nРаунд " << round << "\n";
        std::cout << "Вы: HP " << player->getHp() << "/" << player->getMaxHp();
        std::cout << "   Противник: HP " << enemy->getHp() << "/" << enemy->getMaxHp() << "\n";

        std::cout << "\nВаш ход:\n";
        std::cout << "1. Атака\n";
        std::cout << "2. Защита\n";
        std::cout << "3. Сохранить игру\n";

        int action = 0;
        while (action != 1 && action != 2) {
            action = readInt("Действие: ");

            if (action == 1) {
                player->attack();
                int dmg = calcDamage(player, enemy);
                std::cout << player->getName() << " наносит " << dmg << " урона!\n";
                enemy->takeDamage(dmg);
            }
            else if (action == 2) {
                player->setDefending(true);
                std::cout << player->getName() << " Защита\n";
            }
            else if (action == 3) {
                saveGame(player, enemy, round);
                std::cout << "Продолжайте бой.\n";
                action = 0;
            }
            else {
                std::cout << "Выберите число\n";
            }
        }

        if (!enemy->isAlive()) {
            break;
        }

        std::cout << "\nХод противника:\n";
        enemy->attack();
        int enemyDmg = calcDamage(enemy, player);
        std::cout << enemy->getName() << " наносит " << enemyDmg << " урона!\n";
        player->takeDamage(enemyDmg);

        player->resetDefending();
        enemy->resetDefending();

        round = round + 1;
    }

    std::cout << "\nБой окончен.\n";

    if (player->isAlive()) {
        std::cout << "Победа!\n";
    }
    else {
        std::cout << "Проигрыш!\n";
        std::cout << "Игра окончена.\n";
    }
}

void firstdata() {
    heroes.push_back(std::make_shared<Archer>("Лучник"));
    heroes.push_back(std::make_shared<Warrior>("Воин"));
    heroes.push_back(std::make_shared<Mage>("Маг"));
}

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    firstdata();

    while (true) {
        std::cout << "\n1. Выбрать персонажа и начать бой\n";
        std::cout << "2. Загрузить игру\n";
        std::cout << "0. Выход\n";
        int choice = readInt("Выбор: ");

        if (choice == 1) {
            try {
                std::shared_ptr<Hero> player = selectHero();
                std::shared_ptr<Hero> enemy = selectEnemy();
                int round = 1;
                battle(player, enemy, round);
            }
            catch (const std::exception& e) {
                std::cout << "Ошибка: " << e.what() << "\n";
            }
        }
        else if (choice == 2) {
            std::shared_ptr<Hero> player;
            std::shared_ptr<Hero> enemy;
            int round = 1;
            if (loadGame(player, enemy, round)) {
                try {
                    battle(player, enemy, round);
                }
                catch (const std::exception& e) {
                    std::cout << "Ошибка: " << e.what() << "\n";
                }
            }
        }
        else if (choice == 0) {
            std::cout << "Завершение работы\n";
            break;
        }
        else {
            std::cout << "Выберите число\n";
        }
    }
}