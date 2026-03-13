#include<iostream>
#include <vector>
#include<string>
#include<map>

using namespace std;

// PotionRecipe 클래스: 재료 목록을 vector<string>으로 변경
class PotionRecipe {
public:
    string potionName;
    vector<string> ingredients; // 단일 재료에서 재료 '목록'으로 변경
    int potionStock;

    // 생성자: 재료 목록을 받아 초기화하도록 수정
    PotionRecipe(const string& name, const vector<string>& ingredients)
        : potionName(name), ingredients(ingredients), potionStock(0) {
    }
};

// AlchemyWorkshop 클래스: 레시피 목록을 관리
class AlchemyWorkshop {
public:
    virtual ~AlchemyWorkshop() = default;
    virtual void add(const PotionRecipe& recipe) = 0;
    virtual void Remove(const string name) = 0;
    virtual  vector<PotionRecipe>& getAll()  = 0;
};

class StockManager {
private:
    AlchemyWorkshop& repository;
    int maxStock = 3;
public:
    StockManager(AlchemyWorkshop& repo) : repository(repo) {}

    void upgradeStock() {
        maxStock += 2;
        cout << "창고가 업그레이드 되었습니다!\n 최대 재고: " << maxStock << "\n";
    }

    void initializeStock(string potionName) {
        vector<PotionRecipe>& recipes = repository.getAll();

        for (PotionRecipe& recipe : recipes) {
            if (recipe.potionName == potionName) {
                recipe.potionStock = maxStock;
                cout << potionName << "의 재고가 " << maxStock << "이(가) 되었습니다.\n";
                return;
            }
        }
    }

    void dispensePotion(string potionName) {
        vector<PotionRecipe>& recipes = repository.getAll();

        for (PotionRecipe& recipe : recipes) {
            if (recipe.potionName == potionName) {
                if (recipe.potionStock <= 0) {
                    cout << potionName << "의 재고가 부족합니다.\n";
                    return;
                }
                recipe.potionStock--;
                cout << potionName << "을(를) 지급하였습니다.\n";
                cout << potionName << "의 남은 수량: " << recipe.potionStock << "\n";
                return;
            }
        }
        cout << potionName << "이라는 이름의 물약을 찾지 못했습니다.\n";
    }

    void returnPotion(string potionName) {
        vector<PotionRecipe>& recipes = repository.getAll();

        for (PotionRecipe& recipe : recipes) {
            if (recipe.potionName == potionName) {
                cout << potionName << "의 공병을 받았습니다.\n";
                if (recipe.potionStock < maxStock) {
                    cout << "공병을 받아 " << potionName << "의 재고가 늘어납니다.\n";
                    recipe.potionStock++;
                }
                cout << "현재 " << potionName << "의 재고: " << recipe.potionStock << "\n";
            }
        }
        cout << potionName << "이라는 이름의 물약을 찾지 못했습니다.\n";
    }
};

class RecipeRespository : public AlchemyWorkshop{
private:
    vector<PotionRecipe> recipes;

public:
    void add(const PotionRecipe& recipe) override {
        recipes.push_back(recipe);
    }

    void Remove(const string name) override {
        for (int i = 0; i < recipes.size(); ++i) {
            if (recipes[i].potionName == name) {
                cout << "레시피 " << name << "을(를) 삭제합니다. \n";
                recipes.erase(recipes.begin() + i);
                return;
            }
        }
        cout << name << "의 이름을 가진 레시피를 찾을 수 없습니다.\n";
    }

    vector<PotionRecipe>& getAll()  override{
        return recipes;
    }
};

class RecipeController {
private:
    StockManager* stockmanager;
public:
    RecipeController() : stockmanager(NULL) {}

    void setStockManager(StockManager& sm) {
        stockmanager = &sm;
    }

    void addRecipe(AlchemyWorkshop& aws, const string& name, const vector <string>& ing) {
        vector<PotionRecipe> recipes = aws.getAll();
        for (PotionRecipe recipe : recipes) {
            if (recipe.potionName == name) {
                cout << "이미 " << name << "의 레시피를 보유하고 있습니다.\n";
                return;
            }
        }
        aws.add(PotionRecipe(name, ing));
        cout << ">> 새로운 레시피 '" << name << "'이(가) 추가되었습니다." << endl;

        if (stockmanager != nullptr) {
            stockmanager->initializeStock(name);
        }
    }

    void RemoveRecipe(AlchemyWorkshop& aws, const string& name) {
        aws.Remove(name);
        
    }
};

class RecipeDisplayer {
public:
    void displayAllRecipes(AlchemyWorkshop& aws) const {
        vector<PotionRecipe> recipes = aws.getAll();

        if (recipes.empty()) {
            cout << "아직 등록된 레시피가 없습니다." << endl;
            return;
        }

        cout << "\n--- [ 전체 레시피 목록 ] ---" << endl;
        for (size_t i = 0; i < recipes.size(); ++i) {
            cout << "- 물약 이름: " << recipes[i].potionName << endl;
            cout << "  > 필요 재료: ";

            // 재료 목록을 순회하며 출력
            for (size_t j = 0; j < recipes[i].ingredients.size(); ++j) {
                cout << recipes[i].ingredients[j];
                // 마지막 재료가 아니면 쉼표로 구분
                if (j < recipes[i].ingredients.size() - 1) {
                    cout << ", ";
                }
            }
            cout << endl;
        }
        cout << "---------------------------\n";
    }
};

class RecipeResearcher {
private:
    void searchRecipeByName(PotionRecipe recipe) {
        cout << "- 물약이름: " << recipe.potionName << "\n";
        cout << " > 필요 재료: ";

        for (int i = 0; i < recipe.ingredients.size(); ++i) {
            cout << recipe.ingredients[i];
            if (i != recipe.ingredients.size() - 1) cout << ", ";
            else cout << "\n";
        }
    }

    void searchRecipeByIngredient(vector<PotionRecipe>& result) {
        for (int i = 0; i < result.size(); ++i) {
            cout << result[i].potionName;
            if (i != result.size() - 1) cout << ", ";
            else cout << "\n";
        }
    }
public:
    void searchRecipe(AlchemyWorkshop& aws, string name) {
        vector<PotionRecipe> recipes = aws.getAll();
        vector<PotionRecipe> res;

        cout << "[검색 결과]\n";

        for (PotionRecipe x : recipes) {
            if (x.potionName == name) {
                searchRecipeByName(x);
                return;
            }

            for (string r : x.ingredients) {
                if (r == name) {
                    res.push_back(x);
                    break;
                }
            }
        }

        if (!res.empty()) {
            cout << name << " 포함 레시피: ";
            searchRecipeByIngredient(res);
        }
        else {
            cout << name << "과 동일한 이름의 물약이나, "<< name << "을 포함하는 물약을 찾지 못했습니다.\n";
        }
    }
};

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

    RecipeRespository respository;
    StockManager stockManager(respository);
    RecipeController controller;
    controller.setStockManager(stockManager);
    RecipeDisplayer displayer;
    RecipeResearcher researcher;

    while (true) {
        cout << "⚗️ 연금술 공방 관리 시스템" << endl;
        cout << "1. 레시피 추가" << endl;
        cout << "2. 레시피 삭제\n";
        cout << "3. 모든 레시피 출력" << endl;
        cout << "4. 레시피 검색\n";
        cout << "5. 물약 지급\n";
        cout << "6. 공병 반납\n";
        cout << "7. 창고 업그레이드(최대치 +2)\n";
        cout << "8. 종료" << endl;
        cout << "선택: ";

        int choice;
        cin >> choice;

        if (cin.fail()) {
            cout << "잘못된 입력입니다. 숫자를 입력해주세요." << endl;
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }

        if (choice == 1) {
            string name;
            cout << "물약 이름: ";
            cin.ignore(10000, '\n');
            getline(cin, name);

            // 여러 재료를 입력받기 위한 로직
            vector<string> ingredients_input;
            string ingredient;
            cout << "필요한 재료들을 입력하세요. (입력 완료 시 '끝' 입력)" << endl;

            while (true) {
                cout << "재료 입력: ";
                getline(cin, ingredient);

                // 사용자가 '끝'을 입력하면 재료 입력 종료
                if (ingredient == "끝") {
                    break;
                }
                ingredients_input.push_back(ingredient);
            }

            // 입력받은 재료가 하나 이상 있을 때만 레시피 추가
            if (!ingredients_input.empty()) {
                controller.addRecipe(respository, name, ingredients_input);
            }
            else {
                cout << ">> 재료가 입력되지 않아 레시피 추가를 취소합니다." << endl;
            }

        }
        else if (choice == 2) {
            string name;
            cout << "물약 이름: ";
            cin.ignore(10000, '\n');
            getline(cin, name);

            if (!name.empty()) {
                controller.RemoveRecipe(respository, name);
            }
            else {
                cout << ">> 레시피가 입력되지 않아 레시피 삭제를 취소합니다." << endl;
            }
        }
        else if (choice == 3) {
            displayer.displayAllRecipes(respository);

        }
        else if (choice == 4) {
            string name;
            cout << "찾을 레시피의 이름이나 들어가는 재료를 입력해주세요: ";
            cin.ignore(10000, '\n');
            getline(cin, name);

            if (name.empty()) {
                cout << "레시피/재료 이름이 입력되지 않아 레시피 검색을 취소합니다.\n";
                continue;
            }

            researcher.searchRecipe(respository, name);

        }
        else if (choice == 5) {
            string name;
            cout << "지급할 물약 이름: ";
            cin.ignore(10000, '\n');
            getline(cin, name);

            if (name.empty()) {
                cout << "물약 이름이 입력되지 않아 지급을 취소합니다.\n";
                continue;
            }

            stockManager.dispensePotion(name);
        }
        else if (choice == 6) {
            // 공병 반납
            string name;
            cout << "반납할 공병의 물약 이름: ";
            cin.ignore(10000, '\n');
            getline(cin, name);

            if (name.empty()) {
                cout << "물약 이름이 입력되지 않아 반납을 취소합니다.\n";
                continue;
            }

            stockManager.returnPotion(name);
        }
        else if (choice == 7) {
            stockManager.upgradeStock();
        }
        else if (choice == 8) {
            cout << "공방 문을 닫습니다..." << endl;
            break;
        }
        else {
            cout << "잘못된 선택입니다. 다시 시도하세요." << endl;
        }
        cout << "\n";
    }

	return 0;
}