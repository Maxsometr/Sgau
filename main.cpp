#include <iostream>
#include <memory>
#include <typeinfo>
#include <cstdlib>
#include "Player/Player.h"
#include "Characters/PlayerClass.h"
#include "Items/WeaponQuality.h"
#include "Game/GameState.h"
#include "Characters/CharacterFactory.h"
#include "Characters/Warrior.h"
#include "Characters/Wizard.h"
#include "Characters/Paladin.h"
#include "Game/GameLog.h"
#include "Game/GameStatistics.h"

//-----GUI-----
#include <SFML/Graphics.hpp>
#include <imgui.h>
#include <imgui-SFML.h>



using namespace std;

void ClearScreen()
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void WaitEnter()
{
    cout << "\nНажмите Enter, чтобы продолжить...";
    cin.ignore(10000, '\n');
    cin.get();
}

int main()
{
    setlocale(LC_ALL, "Rus");

    Player player;
    GameState currentState = GameState::MainMenu;
    int selectedClass = 0;
    const char* classes[] = { "Воин", "Маг", "Паладин" };
    const PlayerClass classValues[] = {
        PlayerClass::warrior, PlayerClass::wizard, PlayerClass::paladin };
    string status;
    char heroName[64] = "Герой";

    GameLog Log;


    sf::RenderWindow window(sf::VideoMode({ 1000, 700 }), "Agrarnii");
    window.setFramerateLimit(60);

    if (!ImGui::SFML::Init(window, false))
    {
        return 1;
    }
    ImGuiIO& imguiIO = ImGui::GetIO();
    imguiIO.FontDefault = imguiIO.Fonts->AddFontFromFileTTF(
        "/usr/share/fonts/TTF/DejaVuSans.ttf",
        18.0f, nullptr, imguiIO.Fonts->GetGlyphRangesCyrillic());
    if (!imguiIO.FontDefault)
    {
        imguiIO.FontDefault = imguiIO.Fonts->AddFontDefault();
    }
    if (!ImGui::SFML::UpdateFontTexture())
    {
        return 1;
    }
    sf::Clock clock;

    while (window.isOpen() && currentState != GameState::Exit)
    {
        while (const auto event = window.pollEvent())
        {
            ImGui::SFML::ProcessEvent(window, *event);
            if (event->is<sf::Event::Closed>())
            {
                currentState = GameState::Exit;
                break;
            }
        }
        if (currentState == GameState::Exit)
            break;
        ImGui::SFML::Update(window, clock.restart());
        const ImGuiViewport* viewport = ImGui::GetMainViewport();
        ImGui::SetNextWindowPos(viewport->GetCenter(), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
        ImGui::SetNextWindowSize(ImVec2(520, 560), ImGuiCond_Always);

        switch (currentState)
        {
        case GameState::MainMenu:
        {
            ImGui::Begin("Agrarnii", nullptr,
                ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoMove);
            ImGui::SetCursorPosX((ImGui::GetWindowWidth() - ImGui::CalcTextSize("РПГ").x) * 0.5f);
            ImGui::Text("РПГ");
            ;
            ImGui::Separator();
            ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 16);
            if (ImGui::Button("Создать героя", ImVec2(-1, 42)))
                currentState = GameState::CharacterCreation;
            if (ImGui::Button("Сюжет", ImVec2(-1, 42)))
                currentState = GameState::Story;
            if (ImGui::Button("Характеристики", ImVec2(-1, 42)))
                currentState = GameState::CharacterInfo;
            if (ImGui::Button("Сохранить игру", ImVec2(-1, 42)))
                status = player.Save("save.txt") ? "Игра сохранена!" : "Ошибка сохранения!";
            if (ImGui::Button("Загрузить игру", ImVec2(-1, 42)))
                status = player.Load("save.txt") ? "Игра загружена!" : "Ошибка загрузки!";
            if (!status.empty())
                ImGui::TextWrapped("%s", status.c_str());
            ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 8);
            if (ImGui::Button("Выход", ImVec2(-1, 42)))
                currentState = GameState::Exit;
            ImGui::End();
            break;
        }
        case GameState::CharacterCreation:
        {
            ImGui::Begin("Создание героя", nullptr,
                ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoMove);
            ImGui::Text("Выбери класс и имя героя:");
            ImGui::Combo("Класс", &selectedClass, classes, 3);
            ImGui::InputText("Имя", heroName, sizeof(heroName));
            if (ImGui::Button("Создать", ImVec2(-1, 42)))
            {
                auto newHero = CreateCharacter(classValues[selectedClass]);
                if (newHero)
                {
                    newHero->SetName(heroName);
                    if (auto* warrior = dynamic_cast<Warrior*>(newHero.get()))
                        warrior->AddWeapon("Кулаки", 1);
                    if (auto* wizzard = dynamic_cast<Wizard*>(newHero.get()))
                        wizzard->AddSpell("Вспышка", 1);
                    player.SetCharacter(std::move(newHero));
                    status = "Герой создан!";
                    currentState = GameState::MainMenu;
                }
            }
            if (ImGui::Button("Назад", ImVec2(-1, 42)))
                currentState = GameState::MainMenu;
            ImGui::End();
            break;
        }
        case GameState::Story:
        {
            ImGui::Begin("Сюжет", nullptr,
                ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoMove);
            ImGui::TextWrapped("Путник отправляется к заброшенным руинам. Впереди его ждут тайны, опасности и новые приключения.");
            ImGui::Spacing();
            if (ImGui::Button("Назад", ImVec2(-1, 42)))
                currentState = GameState::MainMenu;
            ImGui::End();
            break;
        }
        case GameState::CharacterInfo:
        {
            ImGui::Begin("Характеристики героя", nullptr,
                ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoMove);
            NPC* character = player.GetCharacter();
            if (character)
            {
                ImGui::Text("Имя: %s", character->GetName().c_str());
                const char* className = "Герой";
                if (character->GetClass() == PlayerClass::warrior)
                    className = "Воин";
                if (character->GetClass() == PlayerClass::wizard)
                    className = "Маг";
                if (character->GetClass() == PlayerClass::paladin)
                    className = "Паладин";
                ImGui::Text("Класс: %s", className);
                ImGui::Text("Уровень: %d", character->GetLevel());
                ImGui::Text("Здоровье: %u", character->GetHealth());
                ImGui::Text("Урон: %u", character->GetDamage());
                ImGui::Text("Броня: %u", character->GetArmor());
                if (Warrior* warrior = dynamic_cast<Warrior*>(character))
                {
                    ImGui::Text("Сила: %d", warrior->GetStrength());
                }
                if (Wizard* wizard = dynamic_cast<Wizard*>(character))
                {
                    ImGui::Text("Интеллект: %d", wizard->GetIntellect());
                }
            }
            else
                ImGui::TextWrapped("Герой ещё не создан. Создай героя или загрузи сохранение.");
            ImGui::Spacing();
            if (ImGui::Button("Назад", ImVec2(-1, 42)))
                currentState = GameState::MainMenu;
            ImGui::End();
            break;
        }
        default:
            break;
        }

        window.clear(sf::Color(30, 30, 40));
        ImGui::SFML::Render(window);
        window.display();
    }
    ImGui::SFML::Shutdown();

    /*while (currentState != GameState::Exit)
    {
        switch (currentState)
        {
            case GameState::MainMenu:
            {
                ClearScreen();
                cout << "================ Главное Меню ================" << endl;
                cout << "1 - Создать героя" << endl;
                cout << "2 - Сюжет" << endl;
                cout << "3 - Характеристики персонажа" << endl;
                cout << "4 - Выход" << endl;
                cout << "==============================================" << endl;
                cout << "Выберите действие: ";

                short menuChoice = 0;
                if (!(cin >> menuChoice))
                {
                    cin.clear();
                    cin.ignore(10000, '\n');
                    ClearScreen();
                    cout << "Некорректный ввод! Введите число от 1 до 4." << endl;
                    WaitEnter();
                    break;
                }

                switch (menuChoice)
                {
                    case 1:
                        currentState = GameState::CharacterCreation;
                        break;
                    case 2:
                        currentState = GameState::Story;
                        break;
                    case 3:
                        currentState = GameState::CharacterInfo;
                        break;
                    case 4:
                        currentState = GameState::Exit;
                        break;
                    default:
                        ClearScreen();
                        cout << "Неверный пункт меню! Выберите число от 1 до 4." << endl;
                        WaitEnter();
                        break;
                }
                break;
            }

            case GameState::CharacterCreation:
            {
                ClearScreen();
                cout << "================ Создание Героя ================" << endl;
                cout << "Присядь, путник, у костра и расскажи кто ты:" << endl;
                cout << "\t1 - воин\n\t2 - маг\n\t3 - паладин" << endl;
                cout << "Твой выбор: ";

                short choice = 0;
                if (!(cin >> choice))
                {
                    cin.clear();
                    cin.ignore(10000, '\n');
                    ClearScreen();
                    cout << "Некорректный ввод! Нужно ввести цифру." << endl;
                    WaitEnter();
                    break;
                }

                auto newHero = CreateCharacter(static_cast<PlayerClass>(choice));
                if (!newHero)
                {
                    ClearScreen();
                    cout << "Таких героев еще не было в наших краях!" << endl;
                    WaitEnter();
                    break;
                }

                player.Create(move(newHero));

                cout << "\nТеперь выбери качество оружия/снаряжения для своего героя:" << endl;
                cout << "\t1 - обычное\n\t2 - необычное\n\t3 - редкое\n\t4 - эпическое\n\t5 - легендарное" << endl;
                cout << "Твой выбор: ";

                short weaponChoice = 0;
                if (!(cin >> weaponChoice) || weaponChoice < 1 || weaponChoice > 5)
                {
                    cin.clear();
                    cin.ignore(10000, '\n');
                    cout << "\nВыбор не распознан, присвоено обычное качество по умолчанию." << endl;
                    weaponChoice = 1;
                }

                NPC* charPtr = player.GetCharacter();
                if (charPtr != nullptr)
                {
                    if (typeid(*charPtr) == typeid(Warrior))
                    {
                        dynamic_cast<Warrior*>(charPtr)->GetWeapon().quality = static_cast<WeaponQuality>(weaponChoice);
                    }
                    else if (typeid(*charPtr) == typeid(Wizard))
                    {
                        dynamic_cast<Wizard*>(charPtr)->LearnSpell().quality = static_cast<WeaponQuality>(weaponChoice);
                    }
                    else if (typeid(*charPtr) == typeid(Paladin))
                    {
                        dynamic_cast<Paladin*>(charPtr)->GetWeapon().quality = static_cast<WeaponQuality>(weaponChoice);
                        dynamic_cast<Paladin*>(charPtr)->LearnSpell().quality = static_cast<WeaponQuality>(weaponChoice);
                    }
                }

                switch (static_cast<WeaponQuality>(weaponChoice))
                {
                    case WeaponQuality::common:
                        cout << "Ты выбрал обычное снаряжение." << endl;
                        break;
                    case WeaponQuality::uncommon:
                        cout << "Ты выбрал необычное снаряжение." << endl;
                        break;
                    case WeaponQuality::rare:
                        cout << "Ты выбрал редкое снаряжение." << endl;
                        break;
                    case WeaponQuality::epic:
                        cout << "Ты выбрал эпическое снаряжение." << endl;
                        break;
                    case WeaponQuality::legendary:
                        cout << "Ты выбрал легендарное снаряжение." << endl;
                        break;
                    default:
                        break;
                }

                cout << "\nГерой успешно создан!" << endl;
                WaitEnter();
                currentState = GameState::MainMenu;
                break;
            }

            case GameState::Story:
            {
                ClearScreen();
                cout << "===================== СЮЖЕТ =====================" << endl;
                if (player.GetCharacter() == nullptr)
                {
                    cout << "Сначала нужно создать героя в главном меню!" << endl;
                }
                else
                {
                    cout << "Путник поднялся с места, поправил экипировку и направился к заброшенным руинам." << endl;
                    cout << "Впереди завывал холодный ветер, предвещая скорую схватку с порождениями тьмы..." << endl;
                }
                cout << "=================================================" << endl;
                WaitEnter();
                currentState = GameState::MainMenu;
                break;
            }

            case GameState::CharacterInfo:
            {
                ClearScreen();
                cout << "================ ХАРАКТЕРИСТИКИ ================" << endl;
                if (player.GetCharacter() == nullptr)
                {
                    cout << "Герой еще не создан! Сначала создайте его через меню." << endl;
                }
                else
                {
                    player.GetInfo();
                }
                cout << "================================================" << endl;
                WaitEnter();
                currentState = GameState::MainMenu;
                break;
            }

            case GameState::Exit:
            {
                break;
            }
        }
    }

    ClearScreen();*/

    return 0;
}