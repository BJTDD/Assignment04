#include <iostream>
#include <vector>
#include <string>
#include <map>

// PotionRecipe 클래스: 재료 목록을 vector<string>으로 변경
class PotionRecipe {
private:
    std::string mPotionName;
    std::vector<std::string> mIngredients;

public:
    // 생성자: 재료 목록을 받아 초기화하도록 수정
    inline PotionRecipe(const std::string& name, const std::vector<std::string>& ingredients)
        : mPotionName(name), mIngredients(ingredients) 
    {
    }
    inline PotionRecipe(const std::string& name, const std::string& ingredient)
        : mPotionName(name), mIngredients{ ingredient } 
    {
    }

    inline const std::string& GetPotionName() const
    {
        return mPotionName;
    }
    inline const std::vector<std::string>& getIngredients() const
    {
        return mIngredients;
    }
    
    void Display() const
    {
        std::cout << "- 물약 이름: " << mPotionName << std::endl;
        std::cout << "  > 필요 재료: ";

        for (size_t i = 0; i < mIngredients.size(); ++i)
        {
            std::cout << mIngredients[i];
            if (i < mIngredients.size() - 1)
                std::cout << ", ";
        }
        std::cout << std::endl;
    }
};




// AlchemyWorkshop 클래스: 레시피 목록을 관리
class AlchemyWorkshop {
private:
    std::vector<PotionRecipe> mRecipes;

public:
    void AddRecipe(const std::string& name, const std::vector<std::string>& ingredients) {
        mRecipes.emplace_back(name, ingredients);
        std::cout << ">> 새로운 레시피 '" << name << "'이(가) 추가되었습니다." << std::endl;
    }

    void AddRecipe(const std::string& name, const std::string& ingredient) {
        mRecipes.emplace_back(name, ingredient);
        std::cout << ">> 새로운 레시피 '" << name << "'이(가) 추가되었습니다." << std::endl;
    }

    

    // 모든 레시피 출력 메서드
    void DisplayAllRecipes() const {
        if (mRecipes.empty()) {
            std::cout << "아직 등록된 레시피가 없습니다." << std::endl;
            return;
        }

        std::cout << "\n--- [ 전체 레시피 목록 ] ---" << std::endl;
        for (const PotionRecipe& recipe : mRecipes)
        {
            recipe.Display();
        }
        std::cout << "---------------------------\n";
    }

    // 물약 이름으로 검색 (물약 이름이 동일한 경우 없음)
    const PotionRecipe* SearchPotionRecipeByName(const std::string& name) const
    {
        for (size_t i = 0; i < mRecipes.size(); ++i)
        {
            if(mRecipes[i].GetPotionName() == name)
                return &mRecipes[i];
        }
        std::cout << "해당 물약은 없습니다." << std::endl;
        return nullptr;
    }

    // 재료로 검색(특정 재료가 포함된 모든 레시피를 찾을 수 있어야)
    const std::vector<PotionRecipe> SearchAllPotionRecipeByIngredient(const std::string& ingredient) const
    {
        std::vector<PotionRecipe> temp;
        for (size_t i = 0; i < mRecipes.size(); ++i)
        {
            if (mRecipes[i].getIngredients().front() == ingredient)
            {
                temp.push_back(mRecipes[i]);
            }
        }
        return temp;
    }

};

int main() {
    AlchemyWorkshop myWorkshop;
    AlchemyWorkshop workshop;

    // 레시피 추가
    workshop.AddRecipe("Healing Potion", "Herb");
    workshop.AddRecipe("Mana Potion", "Magic Water");
    workshop.AddRecipe("Stamina Potion", "Herb");
    workshop.AddRecipe("Fire Resistance Potion", "Fire Flower");

    // 전체 레시피 출력
    workshop.DisplayAllRecipes();

    // 이름으로 레시피 검색
    const PotionRecipe* recipe = workshop.SearchPotionRecipeByName("Mana Potion");
    std::cout << "검색된 레시피: "
        << recipe->GetPotionName() << std::endl;

    // 재료로 레시피 검색
    const std::vector<PotionRecipe> herbRecipes =
        workshop.SearchAllPotionRecipeByIngredient("Herb");

    std::cout << "Herb를 사용하는 레시피 수: "
        << herbRecipes.size() << std::endl;

    while (true) {
        std::cout << "연금술 공방 관리 시스템" << std::endl;
        std::cout << "1. 레시피 추가" << std::endl;
        std::cout << "2. 모든 레시피 출력" << std::endl;
        std::cout << "3. 종료" << std::endl;
        std::cout << "선택: ";

        int choice;
        std::cin >> choice;

        if (std::cin.fail()) {
            std::cout << "잘못된 입력입니다. 숫자를 입력해주세요." << std::endl;
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            continue;
        }

        if (choice == 1) {
            std::string name;
            std::cout << "물약 이름: ";
            std::cin.ignore(10000, '\n');
            std::getline(std::cin, name);

            // 여러 재료를 입력받기 위한 로직
            std::vector<std::string> ingredients_input;
            std::string ingredient;
            std::cout << "필요한 재료들을 입력하세요. (입력 완료 시 '끝' 입력)" << std::endl;

            while (true) {
                std::cout << "재료 입력: ";
                std::getline(std::cin, ingredient);

                // 사용자가 '끝'을 입력하면 재료 입력 종료
                if (ingredient == "끝") {
                    break;
                }
                ingredients_input.push_back(ingredient);
            }

            // 입력받은 재료가 하나 이상 있을 때만 레시피 추가
            if (!ingredients_input.empty()) {
                myWorkshop.AddRecipe(name, ingredients_input);
            }
            else {
                std::cout << ">> 재료가 입력되지 않아 레시피 추가를 취소합니다." << std::endl;
            }

        }
        else if (choice == 2) {
            myWorkshop.DisplayAllRecipes();

        }
        else if (choice == 3) {
            std::cout << "공방 문을 닫습니다..." << std::endl;
            break;

        }
        else {
            std::cout << "잘못된 선택입니다. 다시 시도하세요." << std::endl;
        }
    }

    return 0;
}