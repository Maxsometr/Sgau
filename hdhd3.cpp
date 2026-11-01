#include <iostream>
#include <vector>
#include <memory>
#include <limits>
#include <string>
using namespace std;
//ключевые понятия (принципы) ООП:
//1) наследование
//2) полиморфизм
//3) абстракция
//4) инкапсуляция (геттеры и сеттеры)

// модификаторы доступа:
// public - публичный (доступен внутри класса, внутри наследника и в основном потоке программы)
// private - приватный (доступен только в исходном классе)
// private - НЕ НАСЛЕДУЕТСЯ 
// protected - защищенный (можно изменять в исходном классе и в классах наследниках)

// Если хотя бы один метод/поле виртуальное, то это абстрактный класс который вызвать нельзя

/*
теория enum class 

1 Что такое enum class.
   Это перечисление — тип данных, задающий ограниченный набор
   именованных целочисленных констант (Warrior, Rare и т.д.).
   Нужен, чтобы вместо «магических чисел» (1, 2, 3) в коде стояли
   понятные имена: код читается легче, и ошибиться сложнее.

2 Чем enum class отличается от обычного enum:
   - имена констант видны ТОЛЬКО внутри области перечисления
     (нужно писать CharacterType::Warrior, а не просто Warrior),
     поэтому нет конфликтов имён;
   - нет неявного преобразования в int и обратно — только явный
     static_cast (это ловит многие ошибки на этапе компиляции);
   - можно задать базовый тип: enum class X : unsigned char {...};
   обычный enum неявно конвертируется в int и выносит имена
   в общую область видимости.

3 Преимущества именованных констант вместо магических чисел:
   читаемость (легендарное качество читается лучше, чем 5),
   подсказки редактора, ошибка компиляции при опечатке в имени,
   легко добавить или переупорядочить значения.

4 Связь с целыми числами:
   по умолчанию значения идут 0, 1, 2..., но можно задать свои:
   enum class WeaponQuality { Common = 1, Uncommon, Rare, Epic, Legendary };
   тогда Uncommon == 2, Rare == 3 и т.д.
   Получить число: static_cast<int>(q).
   Получить enum из числа: static_cast<WeaponQuality>(n)
   (нужно следить, чтобы n было корректным значением перечисления).

*/


// Задание 1
enum class CharacterType
{
    Warrior = 1, // воин
    Wizard,      // маг
    Archer,      // лучник
    Rogue        // разбойник
};

// Задание 2
enum class WeaponQuality
{
    Common = 1,  // обычное
    Uncommon,    // необычное
    Rare,        // редкое
    Epic,        // эпическое
    Legendary    // легендарное
};

// Задание 3
short ReadChoice(const string& prompt, short min, short max);

// выбор персонажа с клавиатуры: число переводится в enum class
CharacterType ReadCharacterType()
{
    cout << "\n1 - воин\n2 - маг\n3 - лучник\n4 - разбойник\n";
    return static_cast<CharacterType>(ReadChoice("Выберите персонажа: ", 1, 4));
}

// выбор качества оружия с клавиатуры: число переводится в enum class
WeaponQuality ReadWeaponQuality()
{
    cout << "\nВыберите качество оружия:\n"
        << "\t1 - обычное\n\t2 - необычное\n\t3 - редкое\n\t4 - эпическое\n\t5 - легендарное\n";
    return static_cast<WeaponQuality>(ReadChoice("Ваш выбор: ", 1, 5));
}

// Задание 4
string CharacterDescription(CharacterType type)
{
    switch (type)
    {
    case CharacterType::Warrior:
        return "Воин: крепкий воин, имеет высокую физическую подготовку .\n";
    case CharacterType::Wizard:
        return "Маг: мастер магии, большой урон,умён но физически слаб.\n";
    case CharacterType::Archer:
        return "Лучник: меткий стрелок, стреляет издалека, в бою полагается на опыт.\n";
    case CharacterType::Rogue:
        return "Разбойник: хитёр , знает все окрестности , в бою полагается на внезапное нападение .\n";
    }
    return "Таких героев еще не было в наших равнинах...\n";
}

// Задание 5
unsigned int QualityInfo(WeaponQuality quality)
{
    switch (quality)
    {
    case WeaponQuality::Common:
        cout << "Обычное оружие — без бонусов, зато дёшево.\n";
        return 0;
    case WeaponQuality::Uncommon:
        cout << "Необычное оружие — +1 к урону, чуть лучше обычного.\n";
        return 1;
    case WeaponQuality::Rare:
        cout << "Редкое оружие — +3 к урону, редкая находка в этой чудной долине.\n";
        return 3;
    case WeaponQuality::Epic:
        cout << "Эпическое оружие — +6 к урону, подходит только избранным войнам чудной долины.\n";
        return 6;
    case WeaponQuality::Legendary:
        cout << "Легендарное оружие — +10 к урону, о нём слагают легенды и песни.\n";
        return 10;
    default:
        cout << "Такого качества кузнецы ещё не ковали.\n";
        return 0;
    }
}


string QualityPrefix(WeaponQuality quality)
{
    switch (quality)
    {
    case WeaponQuality::Common:    return "обычный";
    case WeaponQuality::Uncommon:  return "необычный";
    case WeaponQuality::Rare:      return "редкий";
    case WeaponQuality::Epic:      return "эпический";
    case WeaponQuality::Legendary: return "легендарный";
    }
    return "странного вида";
}

// Задание 6
int EnumToInt(WeaponQuality quality) { return static_cast<int>(quality); }
int EnumToInt(CharacterType type) { return static_cast<int>(type); }

WeaponQuality QualityFromIndex(int index)
{
    return static_cast<WeaponQuality>(index);
}


// Задание 7
short ReadChoice(const string& prompt, short min, short max)
{
    short value;
    while (true)
    {
        cout << prompt;
        if (cin >> value && value >= min && value <= max)
            return value;
        cin.clear(); 
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); 
        cout << "Некорректный ввод! Введите число от " << min << " до " << max << ".\n";
    }
}


class NPC
{
protected:
    string name{ "npc" };
    unsigned int damage{ 2 };
    unsigned int health{ 5 };
    short lvl = 1;
    unsigned int armor = 2;
private:
    bool isEnemy = true;
public:
    // Создание конструктора в учебных целях
    // NPC()
    // {   
    //     cout << "NPC создан" << "\n";
    //     name = "npc";
    //     damage = 2;
    //     health = 5;
    //     lvl = 1;
    //     armor = 2;
    // }

    // сеттеры
    unsigned int GetDamage() { return damage; }
    string GetName() { return name; }
    unsigned int GetHealth() { return health; }
    short int GetLvl() { return lvl; }
    unsigned int GetArmor() { return armor; }

    void SetHealth(unsigned int health) { this->health = health; } // геттер

    virtual void GetInfo()
    {
        cout << "имя: " << name << endl;
        cout << "здоровье: " << health << endl;
        cout << "урон: " << damage << endl;
        cout << "уровень: " << lvl << endl;
        cout << "броня: " << armor << endl;
    };
    // Создать NPC нельзя, значит весь класс виртуальный
    virtual void Create() { isEnemy = false; };
    void LvlUp()
    {
        cout << name << " получил новый уровень" << endl;
        ++lvl; // было "lvl;" — уровень не рос, исправлено
        Relaculate();
    }
    void Relaculate() //кастомизировать для война и волшебника зависимости от инт/силы
    {
        damage += (1 + lvl * 0.1);
        health += (1 + lvl * 0.1);
        armor += (1 + lvl * 0.1);
    }

    // Создание деструктора в учебных целях
    // ~NPC()
    // {
    //     cout << "NPC уничтожен" << "\n";
    // }
    virtual ~NPC() = default;
};

struct Weapon
{
    string name{ "weapon" };
    unsigned int damage{ 1 };
    WeaponQuality quality{ WeaponQuality::Common }; // enum хранится прямо в предмете
};

class Warrior : virtual public NPC
{
protected:
    short strength{ 21 };
    vector<Weapon> weapons;
public:
    //конструктор по умолчанию
    Warrior()
    {
        //cout << "конструктор война" << endl;
        damage = 20;
        health = 30;
        armor = 15;
    }
    //кастомный конструктор
    Warrior(string name, unsigned int lvl)
    {
        damage = 20;
        health = 30;
        armor = 15;
        this->name = name; //такой способ задания поля уместен только для сеттер
        for (size_t i = 0; i < lvl; ++i)
        {
            LvlUp();
        }
        //this->lvl = lvl; //this - указывает на конкретный экземпляр класса
    }
    void Create() override
    {
        cout << "Вы создали война\nЗадайте имя игрока\n";
        cin >> name;

        GetInfo();
        GetWeapon();
    };
    void GetInfo() override
    {
        NPC::GetInfo();
        cout << "Персонаж: воин\n";
        cout << "сила: " << strength << endl;
    };
    void GetWeapon()
    {
        WeaponQuality quality = ReadWeaponQuality(); // Требование 3: выбор качества с клавиатуры

        // Требование 6: преобразование enum -> число (индекс редкости)
        cout << "Индекс редкости: " << EnumToInt(quality) << endl;

        unsigned int bonus = QualityInfo(quality);   // Требование 5: switch-case по качеству

        Weapon weapon;
        weapon.damage = bonus;
        weapon.quality = quality;
        weapon.name = QualityPrefix(quality) + " меч";
        weapons.push_back(weapon);

        cout << name << " взял в руки оружие " << weapons[0].name << endl;
        cout << "добавка к урону = " << weapons[0].damage << endl;
    };
    ~Warrior() //деструктор (вызывается сам в момент высвобождения памяти экземпляра)
    {
        cout << name << " пал смертью храбрых" << endl;
    }
};

struct Spell//придумать интересный деструктор для злодеев
{
    string name{ "spell" };
    unsigned int damage{ 1 };
    WeaponQuality quality{ WeaponQuality::Common };
};

class Wizard : virtual public NPC
{
protected:
    short intellect{ 29 };
    vector<Spell> spells;
public:
    Wizard()//конструктор вызывается в момент создания экземпляра
    {
        //cout << "конструктор волшебник" << endl;
        damage = 27;
        health = 21;
        armor = 10;
    }
    void Create() override
    {
        cout << "Вы создали волшебника\nЗадайте имя игрока\n";
        cin >> name;

        GetInfo();
        LearnSpell();
    };
    void GetInfo() override
    {
        NPC::GetInfo();
        cout << "Персонаж: маг\n";
        cout << "интеллект: " << intellect << endl;
    };
    void LearnSpell()
    {
        // у свитка тоже спрашиваем редкость — логика та же, что и у оружия
        WeaponQuality quality = ReadWeaponQuality();

        cout << "Индекс редкости: " << EnumToInt(quality) << endl; // Требование 6

        unsigned int bonus = QualityInfo(quality); // Требование 5

        Spell spell;
        spell.damage = bonus;
        spell.quality = quality;
        spell.name = QualityPrefix(quality) + " вспышка";
        spells.push_back(spell);

        cout << name << " изучил заклинание " << spells[0].name << endl;
        cout << "добавка к урону = " << spells[0].damage << endl;
    };
    ~Wizard()
    {
        cout << name << " испускает дух" << endl;
    }
};

class Evil : public NPC
{
public:
    Evil()
    {
        name = "Злодей";
        health = 10;
        damage = 5;
        armor = 3;
    }
    Evil(string name) : Evil() //делегирование конструктора (то есть вызовется вначале базовый)
    {
        this->name = name;
    }
    Evil(string name, unsigned int damage) : Evil(name)
    {
        this->damage = damage;
    }
    Evil(string name, unsigned int damage, unsigned int health) : Evil(name, damage)
    {
        this->health = health;
    }
    Evil(string name, unsigned int damage, unsigned int health, unsigned int armor) : Evil(name, damage, health)
    {
        this->armor = armor;
    }
    //придумать интересный деструктор для злодеев
};

// множественное наследование!!!!
class Paladin : public Warrior, public Wizard // сколько угодно
{
public:
    Paladin()
    {
        intellect = 25;
        strength = 19;
        health = 25; // неоднозначность, и в том и в том классе есть это поле
        damage = 25; // неоднозначность, и в том и в том классе есть это поле (фиксится за счет virtual)
    }

    void Create() override
    {
        // Реализуйте это в NPC (храните названия класса в каком то поле)
        cout << "Вы создали паладина\nЗадайте имя игрока\n";
        cin >> name;

        GetInfo();
        GetWeapon();
        LearnSpell();
    };
    void GetInfo() override
    {
        NPC::GetInfo();
        cout << "интеллект: " << intellect << endl;
    };
    ~Paladin()
    {
        cout << name << " отправляется к праотцам" << "\n";
    }
};

// лучник — по заданию входит в перечисление персонажей
class Archer : public NPC
{
protected:
    short agility{ 24 }; // сноровка
    vector<Weapon> weapons;
public:
    Archer()
    {
        damage = 15;
        health = 20;
        armor = 8;
    }
    void Create() override
    {
        cout << "Вы создали лучника\nЗадайте имя игрока\n";
        cin >> name;

        GetInfo();
        GetWeapon();
    };
    void GetInfo() override
    {
        NPC::GetInfo();
        cout << "Персонаж: лучник\n";
        cout << "сноровка: " << agility << endl;
    };
    void GetWeapon()
    {
        WeaponQuality quality = ReadWeaponQuality(); // Требование 3

        cout << "Индекс редкости: " << EnumToInt(quality) << endl; // Требование 6

        unsigned int bonus = QualityInfo(quality);   // Требование 5

        Weapon weapon;
        weapon.damage = bonus;
        weapon.quality = quality;
        weapon.name = QualityPrefix(quality) + " лук";
        weapons.push_back(weapon);

        cout << name << " взял в руки оружие " << weapons[0].name << endl;
        cout << "добавка к урону = " << weapons[0].damage << endl;
    };
    ~Archer()
    {
        cout << name << " опускает лук" << endl;
    }
};

// разбойник — последний из четырёх персонажей задания
class Rogue : public NPC
{
protected:
    short cunning{ 23 }; // хитрость
    vector<Weapon> weapons;
public:
    Rogue()
    {
        damage = 18;
        health = 22;
        armor = 6;
    }
    void Create() override
    {
        cout << "Вы создали разбойника\nЗадайте имя игрока\n";
        cin >> name;

        GetInfo();
        GetWeapon();
    };
    void GetInfo() override
    {
        NPC::GetInfo();
        cout << "Персонаж: разбойник\n";
        cout << "хитрость: " << cunning << endl;
    };
    void GetWeapon()
    {
        WeaponQuality quality = ReadWeaponQuality(); // Требование 3

        cout << "Индекс редкости: " << EnumToInt(quality) << endl; // Требование 6

        unsigned int bonus = QualityInfo(quality);   // Требование 5

        Weapon weapon;
        weapon.damage = bonus;
        weapon.quality = quality;
        weapon.name = QualityPrefix(quality) + " кинжал";
        weapons.push_back(weapon);

        cout << name << " взял в руки оружие " << weapons[0].name << endl;
        cout << "добавка к урону = " << weapons[0].damage << endl;
    };
    ~Rogue()
    {
        cout << name << " тает в тени" << endl;
    }
};

// дружественные классы 
class Player
{
private:
    unique_ptr<NPC> currentCharacter{ nullptr };
public:
    void Create(unique_ptr<NPC> character)
    {
        currentCharacter = move(character);
        currentCharacter->Create();
    }
    NPC* GetCharacter()
    {
        return currentCharacter.get();
    }
    void GetInfo()
    {
        if (currentCharacter) {
            currentCharacter->GetInfo();
        }
        else cout << "Персонаж не создан\n";
    }
};

int main()
{
    Player player;

    cout << "Присядь путник у костра и расскажи, кто ты\n";
    cout << "\t1 - воин\n\t2 - маг\n\t3 - лучник\n\t4 - разбойник\n";

    // Требование 3: выбор персонажа с клавиатуры
    CharacterType type = ReadCharacterType();

    // Требование 6: enum -> число при выводе индекса выбранного варианта
    cout << "Класс персонажа №" << EnumToInt(type) << "\n";

    // Требование 4: switch-case обработал выбор — выводим краткое описание
    cout << CharacterDescription(type);

    // Требование 4 (продолжение): по выбранному персонажу создаём героя
    switch (type)
    {
    case CharacterType::Warrior:
        player.Create(make_unique<Warrior>());
        break;
    case CharacterType::Wizard:
        player.Create(make_unique<Wizard>());
        break;
    case CharacterType::Archer:
        player.Create(make_unique<Archer>());
        break;
    case CharacterType::Rogue:
        player.Create(make_unique<Rogue>());
        break;
    default: // страховка, хотя ReadChoice уже гарантирует диапазон
        cout << "Таких героев еще не было в наших краях...\n";
        return 0;
    }
    player.GetInfo();
    // Warrior* warrior = new Warrior("друг война", 5); //как только создал новый экземпляр, для него вызвался конструктор
    // warrior->GetInfo(); //стрелка работает с указателями
       // warrior->GetHealth();
    // delete warrior;
    // warrior = nullptr;

    // Wizard wizard;

    // // превратить злодеев в вектор (указателей, умных)
    // Evil evil1, evil2("Кабанчик"), evil3("Гнолл", 12),
    //  evil4("Гнолл Дробитель",15,20), evil5("Дракон",50,100,200);

    // evil1.GetInfo();
    // evil2.GetInfo();
    // evil3.GetInfo();
    // evil4.GetInfo();
    // evil5.GetInfo();

    return 0;
}

