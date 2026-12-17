#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

int potionsAvailable = 2;
int playerCurrentHP , EnemyCurrentHp;


struct entity
{
    char Name[40];
    int MaxHealth;
    int MaxDamage;
    int MinDamage;
    int damageChance;
} ;

struct entity player = {"Aditya", 30, 10, 5, 100};

struct entity enemies[3] = {
    {"Goblin", 25, 5, 1, 100},
    {"Guard", 40, 10, 5, 100},    
    {"Boss", 50, 20, 15, 40}
};

void LevelUp(){
    player.MaxHealth += 10;
    player.MaxDamage += 10;
    player.MinDamage += 10;

    printf("Your Max health increases to: %d\n", player.MaxHealth);
    printf("\nYour Max damage range has been increased to: %d - %d\n", player.MinDamage, player.MaxDamage );
}


int PrintHp(struct entity enemy){
    

    int PlayerBoxes = playerCurrentHP * 20 / player.MaxHealth;
    int EnemyBoxes = EnemyCurrentHp * 20 / enemy.MaxHealth;
    if (playerCurrentHP > 0 && PlayerBoxes == 0) PlayerBoxes = 1;
    if (EnemyCurrentHp > 0 && EnemyBoxes == 0) EnemyBoxes = 1;

    printf("\n\n%s \t \t \t \t \t%s\n", player.Name, enemy.Name);
    printf("[");
    for (int i = 0; i < PlayerBoxes; i++){
        printf("#");
    }
    for (int i = 0; i < 20 - PlayerBoxes; i++){
        printf("-");
    }
    printf("]\t\t\t");

    printf("[");
    for (int i = 0; i < EnemyBoxes; i++){
        printf("#");
    }
    for (int i = 0; i < 20 - EnemyBoxes; i++){
        printf("-");
    }
    printf("]\t\t\t\n");
    return 0;
}

int Options(){
    int option = 0;
    printf("1. Fight\t 2. Defend\t 3. Potion(%d)\t 4. Run\n\n", potionsAvailable);
    while (option != 1 && option != 2 && option != 3 && option != 4)
    {
        printf("Choose Your option: ");
        scanf ("%d", &option);
        if (potionsAvailable == 0 && option == 3) {
            printf("Error: You are out of Potions!\n");
            option = 0;
        }
    }
    
    return option;
}

int roll(int lo, int hi){
    return (rand() % (hi - lo + 1)) + lo;
}

int fight(struct entity enemy){
    int defend = 0;
    int exit = 0;
    int Finaloutcome = 0 ; // 0 = Loss 1 = Win 2 = Run
    const int Incr = 10;
    EnemyCurrentHp = enemy.MaxHealth;
    printf("%d", enemy.MaxHealth);

     while (playerCurrentHP > 0 && EnemyCurrentHp > 0)
        {
            PrintHp(enemy);
            int option = Options();

            switch (option)
            {
                case 1:
                    {
                        int damage = roll(player.MinDamage, player.MaxDamage);
                        EnemyCurrentHp -= damage;
                        sleep(2);
                        printf("\nState: A critical hit! %d damage was inflicted by you.\n", damage);
                        if (EnemyCurrentHp <= 0) {
                            Finaloutcome = 1;
                            return Finaloutcome;
                        };
                        break;
                    }
                    
            
                case 2:
                    {
                        defend = 1;
                        sleep(2);
                        printf("\nState: %s in Defence!\n", player.Name);
                        break;
                    }
                    
                
                case 3:
                    {
                        potionsAvailable--;
                        if (playerCurrentHP == player.MaxHealth){
                            sleep(2);
                            printf("\nState: Potion consumed HP increased by 0\n");
                        }
                        else {
                            sleep(2);
                            int availHealthInc = player.MaxHealth - playerCurrentHP;
                            if (availHealthInc >= 10){
                                playerCurrentHP += Incr;
                                printf("\nState: Potion consumed HP increased by 10\n");
                            }
                            else {
                                playerCurrentHP += availHealthInc;
                                printf("\nState: Potion consumed HP increased by %d\n", availHealthInc);
                            }
                        }
                        break;
                    }
                    

                case 4:
                    {
                        int chances = roll(1, 100);
                        if (chances <= 50){
                            sleep(2);
                            printf("\nState: Failed to run! You Lost a move!\n");
                        }
                        else {
                            exit = 1;
                            sleep(2);
                            printf("\nState: Successfully escaped %s!\n", enemy.Name);
                        }
                        break;
                    }
                    
                
                default:
                    break;
            }

            if (exit == 1) {
                Finaloutcome = 2;
                return Finaloutcome;
            };

            int damage = roll(enemy.MinDamage, enemy.MaxDamage);
            if (defend == 1){
                defend = 0;
                damage /= 2;
            }
            playerCurrentHP -= damage;
            sleep(3);
            printf("\nState: A critical hit! %d damage was inflicted by %s.\n", damage, enemy.Name);
            sleep(2);
        }
        if (EnemyCurrentHp <= 0) Finaloutcome = 1;
        else if (playerCurrentHP <= 0) Finaloutcome = 0;
        return Finaloutcome;
}

int main(){
    srand(time(NULL));  
    playerCurrentHP = player.MaxHealth;    
    int count = sizeof(enemies) / sizeof(enemies[0]);
    for (int i = 0; i < count; i++) {
        int result = fight(enemies[i]);
        if (result == 0){
            printf("\nYou Lost! But Brave worrior you shall not give up\n");
            return 0;
        }
        else if ( result == 1){
            LevelUp();
        }
        else if (result == 2){
            printf("\nNo Level Up was rewarded\n");
        }

        printf("Level: %d cleared. Get ready for the next enemy: %s\n", i+1, enemies[i+1].Name);

    }
}
