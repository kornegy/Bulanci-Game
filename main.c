#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL.h>
#include <stdbool.h>
#include <SDL2/SDL_ttf.h>

#define SCREEN_WIDTH 1100
#define SCREEN_HEIGHT 750
#define MAX_BULLETS 500

SDL_Renderer* renderer = NULL;
enum Direction { UP, DOWN, LEFT, RIGHT };
enum Direction1 { UP1, DOWN1, LEFT1, RIGHT1 };
enum Direction2 { UP2, DOWN2, LEFT2, RIGHT2 };

// Init SDL Windiw and create Render
SDL_Window* initSDL() 
{
    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window *window = SDL_CreateWindow("Bulanci", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, SCREEN_WIDTH, SCREEN_HEIGHT, SDL_WINDOW_SHOWN);

    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
}
// Function to check the collision
bool isCollision(int x1, int y1, int w1, int h1, int x2, int y2, int w2, int h2)
{
    return (x1 < x2 + w2 &&
            x1 + w1 > x2 &&
            y1 < y2 + h2 &&
            y1 + h1 > y2);
}

typedef struct 
{
    int x, y;
    int size;
    float bullet_speed;
    float rotation;
    enum Direction direction;
} Bullets;

Bullets bullet[MAX_BULLETS];

int bulletAmount = 0;

int main()
{
    bool collision = true;
    bool collision2 = true;
    srand(time(NULL));
    int time = 0;
    int score = 0;
    int hp = 100;
    char arr[10];
    int ammosize = 6;
    int bullet_speed = 0;

    SDL_Window *window = initSDL();

    IMG_Init(IMG_INIT_PNG);
    TTF_Init();

    SDL_Texture* image = IMG_LoadTexture(renderer, "Main IMG/map.png");
    //Main player
    SDL_Texture* playerUp = IMG_LoadTexture(renderer, "Main IMG/Player/playerBack.png");
    SDL_Texture* playerDown = IMG_LoadTexture(renderer, "Main IMG/Player/playerFront.png");
    SDL_Texture* playerLeft = IMG_LoadTexture(renderer, "Main IMG/Player/playerLeft.png");
    SDL_Texture* playerRight = IMG_LoadTexture(renderer, "Main IMG/Player/playerRight.png");
    SDL_Texture* playerDeadUp = IMG_LoadTexture(renderer, "Main IMG/Player/playerDeadUp.png");
    SDL_Texture* playerDeadLeft = IMG_LoadTexture(renderer, "Main IMG/Player/playerDeadLeft.png");
    SDL_Texture* playerDeadRight = IMG_LoadTexture(renderer, "Main IMG/Player/playerDeadRight.png");
    SDL_Texture* playerDeadDown = IMG_LoadTexture(renderer, "Main IMG/Player/playerDeadDown.png");
    // NPC 1
    SDL_Texture* npc1Down = IMG_LoadTexture(renderer, "Main IMG/NPC1/npc1Front.png");
    SDL_Texture* npc1Up = IMG_LoadTexture(renderer, "Main IMG/NPC1/npc1Back.png");
    SDL_Texture* npc1Left = IMG_LoadTexture(renderer, "Main IMG/NPC1/npc1Left.png");
    SDL_Texture* npc1Right = IMG_LoadTexture(renderer, "Main IMG/NPC1/npc1Right.png");
    SDL_Texture* npc1DeadLeft = IMG_LoadTexture(renderer, "Main IMG/NPC1/npc1DeadLeft.png");
    SDL_Texture* npc1DeadRight = IMG_LoadTexture(renderer, "Main IMG/NPC1/npc1DeadRight.png");
    SDL_Texture* npc1DeadUp = IMG_LoadTexture(renderer, "Main IMG/NPC1/npc1DeadUp.png");
    SDL_Texture* npc1DeadDown = IMG_LoadTexture(renderer, "Main IMG/NPC1/npc1DeadDown.png");
    // NPC 2
    SDL_Texture* npc2Down = IMG_LoadTexture(renderer, "Main IMG/NPC2/npc2Front.png");
    SDL_Texture* npc2Up = IMG_LoadTexture(renderer, "Main IMG/NPC2/npc2Back.png");
    SDL_Texture* npc2Left = IMG_LoadTexture(renderer, "Main IMG/NPC2/npc2Left.png");
    SDL_Texture* npc2Right = IMG_LoadTexture(renderer, "Main IMG/NPC2/npc2Right.png");
    SDL_Texture* npc2DeadLeft = IMG_LoadTexture(renderer, "Main IMG/NPC2/npc2DeadLeft.png");
    SDL_Texture* npc2DeadRight = IMG_LoadTexture(renderer, "Main IMG/NPC2/npc2DeadRight.png");
    SDL_Texture* npc2DeadUp = IMG_LoadTexture(renderer, "Main IMG/NPC2/npc2DeadUp.png");
    SDL_Texture* npc2DeadDown = IMG_LoadTexture(renderer, "Main IMG/NPC2/npc2DeadDown.png");
    // Bullet
    SDL_Texture* bulletTexture = IMG_LoadTexture(renderer, "Main IMG/bullet.png");
    //Start Scren
    SDL_Texture* startScreen = IMG_LoadTexture(renderer, "Main IMG/start_screen.png");

    TTF_Font* Text = TTF_OpenFont("Text.ttf", 24);
    SDL_Color Black = {0, 0, 0};
    SDL_Color Red = {150, 0, 0};
    SDL_Color Yellow = {255, 255, 0};

    //Score Text
    SDL_Surface* scores = TTF_RenderText_Solid(Text, "Score: 0", Black); 
    SDL_Texture* score_texture = SDL_CreateTextureFromSurface(renderer, scores);

    //Health Point Text
    SDL_Surface* health = TTF_RenderText_Solid(Text, "Health: 100", Red); 
    SDL_Texture* health_texture = SDL_CreateTextureFromSurface(renderer, health);

    SDL_Surface* win = TTF_RenderText_Solid(Text, "YOU WIN!", Yellow); 
    SDL_Texture* win_texture = SDL_CreateTextureFromSurface(renderer, win);

    SDL_Texture* currentTexture = playerUp;

    SDL_Texture* npc1Texture = NULL;
    npc1Texture = npc1Right;

    SDL_Texture* npc2Texture = NULL;
    npc2Texture = npc2Right;

    SDL_Rect player;
    player.x = 100;
    player.y = 100;
    player.h = 75;
    player.w = 75;

    SDL_Rect npc1;
    npc1.x = 50;
    npc1.y = 200;
    npc1.h = 75;
    npc1.w = 75;

    SDL_Rect npc2;
    npc2.x = 50;
    npc2.y = 450;
    npc2.h = 75;
    npc2.w = 75;

    SDL_Rect mashroom;
    mashroom.x = 450;
    mashroom.y = 65;
    mashroom.h = 185;
    mashroom.w = 255;

    SDL_Rect wood;
    wood.x = 300;
    wood.y = 450;
    wood.h = 65;
    wood.w = 125;

    SDL_Rect brush;
    brush.x = 840;
    brush.y = 310;
    brush.h = 65;
    brush.w = 125;

    SDL_Rect score_texture_rect; 
    score_texture_rect.x = 500; 
    score_texture_rect.y = 685;
    score_texture_rect.w = 100;
    score_texture_rect.h = 30;

    SDL_Rect health_texture_rect; 
    health_texture_rect.x = 200; 
    health_texture_rect.y = 665;
    health_texture_rect.w = 130;
    health_texture_rect.h = 35;

    SDL_Rect clickRect = {1,1,1,1};

    SDL_Rect start_button;
    start_button.x = 420;
    start_button.y = 470;
    start_button.h = 60;
    start_button.w = 310;

    SDL_Rect win_texture_rect;
    win_texture_rect.x = 390;
    win_texture_rect.y = 330;
    win_texture_rect.h = 60;
    win_texture_rect.w = 310;

    // NPC2 OBZOR PLAYERA
    SDL_Rect npc2RectZoneUP = { npc2.x, npc2.y - 100, npc2.w, 100 };
    SDL_Rect npc2RectZoneDOWN = { npc2.x, npc2.y + npc2.h, npc2.w, 100 };
    SDL_Rect npc2RectZoneLEFT = { npc2.x - 100, npc2.y, 100, npc2.h };
    SDL_Rect npc2RectZoneRIGHT = { npc2.x + npc2.w, npc2.y, 100, npc2.h };

    // Masiv (info pro bullet)
    for (int i = 0; i < MAX_BULLETS; ++i) {
        bullet[i].x = -100;
        bullet[i].y = -100;
        bullet[i].size = 10;
        bullet[i].bullet_speed = 10.0f;
        bullet[i].rotation = 0.0f;
    }

    enum Direction playerDirection = DOWN;

    int NPC_position = 0;

    if (!renderer)
    {
        SDL_DestroyWindow(window);
        IMG_Quit();
        SDL_Quit();
        exit(1);
    }
    if (!image)
    {
        printf("Could not load image");
        SDL_Quit();
        return 1;
    }

    SDL_Event action;

    bool exit = false;
    bool menu = true;
    SDL_Texture* currentMap = NULL;

    while (!exit)
    {
        while (menu)
        {
            SDL_RenderClear(renderer);
            currentMap = startScreen;
            SDL_RenderCopy(renderer, startScreen, NULL, NULL);
            SDL_Delay(10);
            SDL_RenderPresent(renderer);
            
            while (SDL_PollEvent(&action))
            {            
                if(action.type == SDL_QUIT)
                {
                    exit = true;
                    menu = false;
                }
                if(action.type == SDL_MOUSEBUTTONDOWN && action.button.button == SDL_BUTTON_LEFT)
                {
                    clickRect.x = action.button.x;
                    clickRect.y = action.button.y;
                    if(SDL_HasIntersection(&clickRect, &start_button))
                    {
                        menu = false;
                        currentMap = image;

                    }
                }
            }    
        }
        
        while (SDL_PollEvent(&action) != 0)
        {
            if (action.type == SDL_KEYDOWN &&
                action.key.keysym.sym == SDLK_RETURN ||
                action.type == SDL_QUIT)
                {
                    exit = true;
                }

            if (action.type == SDL_KEYDOWN)
            {
                // PLAYER MOVEMENT
                switch (action.key.keysym.sym)
                {
                case SDLK_w:
                    currentTexture = playerUp;
                    playerDirection = UP;
                    bullet_speed = 0;
                    break;
                case SDLK_s:
                    currentTexture = playerDown;
                    playerDirection = DOWN;
                    bullet_speed = 0;
                    break;
                case SDLK_a:
                    currentTexture = playerLeft;
                    playerDirection = LEFT;
                    bullet_speed = 0;
                    break;
                case SDLK_d:
                    currentTexture = playerRight;
                    playerDirection = RIGHT;
                    bullet_speed = 0;
                    break;

                case SDLK_SPACE:
                    if (bulletAmount < MAX_BULLETS && bulletAmount < ammosize-1)
                    {
                        enum Direction bulletDirection = playerDirection;

                        bullet[bulletAmount].x = player.x + player.w / 2 - bullet[bulletAmount].size / 2;
                        bullet[bulletAmount].y = player.y + player.h / 2 - bullet[bulletAmount].size / 2;
                        bullet[bulletAmount].bullet_speed = 10.0f;
                        bullet[bulletAmount].rotation = 0.0f;
                        bullet[bulletAmount].direction = bulletDirection;
                        bulletAmount++;
                    }
                    break;
                case SDLK_r:
                if (bulletAmount < MAX_BULLETS && bulletAmount == ammosize-1)
                    {
                        enum Direction bulletDirection = playerDirection;

                        bullet[bulletAmount].x = player.x + player.w / 2 - bullet[bulletAmount].size / 2;
                        bullet[bulletAmount].y = player.y + player.h / 2 - bullet[bulletAmount].size / 2;
                        bullet[bulletAmount].bullet_speed = 10.0f;
                        bullet[bulletAmount].rotation = 0.0f;
                        bullet[bulletAmount].direction = bulletDirection;
                        bulletAmount++;
                    }
                default:
                    break;
                }
            }
        }

        SDL_RenderClear(renderer);
        SDL_RenderCopy(renderer, currentMap, NULL, NULL);
        
        while( bullet_speed < 10 )
        {
            
            switch (playerDirection)
            {
            case UP:
            if (player.y > 5)
            {
                if (!isCollision(player.x, player.y - 10, player.w, player.h, npc1.x, npc1.y, npc1.w, npc1.h)
                    && !isCollision(player.x, player.y - 10, player.w, player.h, npc2.x, npc2.y, npc2.w, npc2.h)
                    && !isCollision(player.x, player.y - 10, player.w, player.h, mashroom.x, mashroom.y, mashroom.w, mashroom.h)
                    && !isCollision(player.x, player.y - 10, player.w, player.h, wood.x, wood.y, wood.w, wood.h)
                    && !isCollision(player.x, player.y - 10, player.w, player.h, brush.x, brush.y, brush.w, brush.h))
                {    
                    player.y --;
                }
            }
                break;
            case DOWN:
            if (player.y < SCREEN_HEIGHT - 215)
            {
                if (!isCollision(player.x, player.y + 10, player.w, player.h, npc1.x, npc1.y, npc1.w, npc1.h)
                    && !isCollision(player.x, player.y + 10, player.w, player.h, npc2.x, npc2.y, npc2.w, npc2.h)
                    && !isCollision(player.x, player.y + 10, player.w, player.h, mashroom.x, mashroom.y, mashroom.w, mashroom.h)
                    && !isCollision(player.x, player.y + 10, player.w, player.h, wood.x, wood.y, wood.w, wood.h)
                    && !isCollision(player.x, player.y + 10, player.w, player.h, brush.x, brush.y, brush.w, brush.h))
                {
                    player.y ++;
                }
            }
                break;
            case LEFT:
            if (player.x > 0)
            {
                if (!isCollision(player.x - 10, player.y, player.w, player.h, npc1.x, npc1.y, npc1.w, npc1.h)
                    && !isCollision(player.x - 10, player.y, player.w, player.h, npc2.x, npc2.y, npc2.w, npc2.h)
                    && !isCollision(player.x - 10, player.y, player.w, player.h, mashroom.x, mashroom.y, mashroom.w, mashroom.h)
                    && !isCollision(player.x - 10, player.y, player.w, player.h, wood.x, wood.y, wood.w, wood.h)
                    && !isCollision(player.x - 10, player.y, player.w, player.h, brush.x, brush.y, brush.w, brush.h))
                {
                    player.x --;
                }
            }
                break;
            case RIGHT:
            if (player.x < SCREEN_WIDTH - player.w)
            {
                if (!isCollision(player.x + 10, player.y, player.w, player.h, npc1.x, npc1.y, npc1.w, npc1.h)
                    && !isCollision(player.x + 10, player.y, player.w, player.h, npc2.x, npc2.y, npc2.w, npc2.h)
                    && !isCollision(player.x + 10, player.y, player.w, player.h, mashroom.x, mashroom.y, mashroom.w, mashroom.h)
                    && !isCollision(player.x + 10, player.y, player.w, player.h, wood.x, wood.y, wood.w, wood.h)
                    && !isCollision(player.x + 10, player.y, player.w, player.h, brush.x, brush.y, brush.w, brush.h))
                {
                    player.x ++;
                }
            }
                break;
            default:
                break;
            }
            bullet_speed++;
        }
        //Bullet DIRACTION
        for (int i = 0; i < bulletAmount; i++)
        {
            switch (bullet[i].direction)
            {
                case UP:
                    bullet[i].y -= bullet[i].bullet_speed;
                    break;
                case DOWN:
                    bullet[i].y += bullet[i].bullet_speed;
                    break;
                case LEFT:
                    bullet[i].x -= bullet[i].bullet_speed;
                    break;
                case RIGHT:
                    bullet[i].x += bullet[i].bullet_speed;
                    break;
                default:
                    break;
            }

            SDL_Rect bulletRect = { bullet[i].x, bullet[i].y, bullet[i].size, bullet[i].size };

            SDL_RenderCopyEx(renderer, bulletTexture, NULL, &bulletRect, bullet[i].rotation, NULL, SDL_FLIP_NONE);
        }

        for(int i = 0; i <= ammosize; i++)
        {
            if(bulletAmount == ammosize)
                bulletAmount = 0;

            if(isCollision(bullet[i].x + 30, bullet[i].y, bullet[i].size, bullet[i].size, mashroom.x, mashroom.y, mashroom.w + 60, mashroom.h + 40)
            || isCollision(bullet[i].x + 30, bullet[i].y, bullet[i].size, bullet[i].size, brush.x, brush.y+10, brush.w+30, brush.h+40) 
            || isCollision(bullet[i].x + 30, bullet[i].y, bullet[i].size, bullet[i].size, 0, 615, 1100, 135))
            {
                bullet[i].x = -50;
                bullet[i].y = -50;
            }

                // NPC1 OBZOR PLAYERA
            SDL_Rect npc1RectZoneUP = { npc1.x, npc1.y - 750, npc1.w, 750 };
            SDL_Rect npc1RectZoneDOWN = { npc1.x, npc1.y + npc1.h, npc1.w, 750 };
            SDL_Rect npc1RectZoneLEFT = { npc1.x - 1100, npc1.y, 1100, npc1.h };
            SDL_Rect npc1RectZoneRIGHT = { npc1.x + npc1.w, npc1.y, 1100, npc1.h };

            if(time > 100)
            {
                if (SDL_HasIntersection(&npc1RectZoneUP, &player))
                {
                    npc1Texture = npc1Up;
                }
                else if (SDL_HasIntersection(&npc1RectZoneRIGHT, &player))
                {
                    npc1Texture = npc1Right;
                }
                else if (SDL_HasIntersection(&npc1RectZoneLEFT, &player))
                {
                    npc1Texture = npc1Left;
                }
                else if (SDL_HasIntersection(&npc1RectZoneDOWN, &player))
                {
                    npc1Texture = npc1Down;
                }
            }

            // NPC2

            SDL_Rect npc2RectZoneUP = { npc2.x, npc2.y - 750, npc2.w, 750 };
            SDL_Rect npc2RectZoneDOWN = { npc2.x, npc2.y + npc2.h, npc2.w, 750 };
            SDL_Rect npc2RectZoneLEFT = { npc2.x - 1100, npc2.y, 1100, npc2.h };
            SDL_Rect npc2RectZoneRIGHT = { npc2.x + npc2.w, npc2.y, 1100, npc2.h };

            if(time > 100)
            {
                if (SDL_HasIntersection(&npc2RectZoneUP, &player))
                {
                    npc2Texture = npc2Up;
                }
                else if (SDL_HasIntersection(&npc2RectZoneRIGHT, &player))
                {
                    npc2Texture = npc2Right;
                }
                else if (SDL_HasIntersection(&npc2RectZoneLEFT, &player))
                {
                    npc2Texture = npc2Left;
                }
                else if (SDL_HasIntersection(&npc2RectZoneDOWN, &player))
                {
                    npc2Texture = npc2Down;
                }
            }
        
            if(isCollision(bullet[i].x, bullet[i].y, bullet[i].size, bullet[i].size, npc1.x, npc1.y, npc1.w, npc1.h))
            {
                if(npc1Texture == npc1Right)
                {
                    npc1Texture = npc1DeadRight;
                    time = 0;
                    score += 10;
                    bullet[i].x = -50;
                    bullet[i].y = -50;
                }
                if(npc1Texture == npc1Left)
                {
                    npc1Texture = npc1DeadLeft;
                    time = 0;
                    score += 10;
                    bullet[i].x = -50;
                    bullet[i].y = -50;
                }
                
                if(npc1Texture == npc1Up)
                {
                    npc1Texture = npc1DeadUp;
                    time = 0;
                    score += 10;
                    bullet[i].x = -50;
                    bullet[i].y = -50;
                }
                if(npc1Texture == npc1Down)
                {
                    npc1Texture = npc1DeadDown;
                    time = 0;
                    score += 10;
                    bullet[i].x = -50;
                    bullet[i].y = -50;
                }
                                
            }

            if(isCollision(bullet[i].x, bullet[i].y, bullet[i].size, bullet[i].size, npc2.x, npc2.y, npc2.w, npc2.h))
            {
                if(npc2Texture == npc2Right)
                {
                    npc2Texture = npc2DeadRight;
                    time = 0;
                    score += 10;
                    bullet[i].x = -50;
                    bullet[i].y = -50;
                }
                if(npc2Texture == npc2Left)
                {
                    npc2Texture = npc2DeadLeft;
                    time = 0;
                    score += 10;
                    bullet[i].x = -50;
                    bullet[i].y = -50;
                }
                if(npc2Texture == npc2Up)
                {
                    npc2Texture = npc2DeadUp;
                    time = 0;
                    score += 10;
                    bullet[i].x = -50;
                    bullet[i].y = -50;
                }
                if(npc2Texture == npc2Down)
                {
                    npc2Texture = npc2DeadDown;
                    time = 0;
                    score += 10;
                    bullet[i].x = -50;
                    bullet[i].y = -50;
                    
                }            
            }

            sprintf(arr, "Score: %d", score );
            scores = TTF_RenderText_Solid(Text, arr, Black);    
            score_texture = SDL_CreateTextureFromSurface(renderer, scores);
            
        }

        if((npc1Texture == npc1DeadLeft || npc1Texture == npc1DeadRight || npc1Texture == npc1DeadUp || npc1Texture == npc1DeadDown) && time == 100)
        {
            while(collision2)
            {
                int randX = rand() % (SCREEN_WIDTH-75);
                int randY = rand() % (SCREEN_HEIGHT-250);
                npc1.x = randX;
                npc1.y = randY;

                if(isCollision(npc1.x, npc1.y, npc1.w, npc1.h, player.x, player.y, player.w, player.h) 
                    || isCollision(npc1.x, npc1.y, npc1.w, npc1.h, mashroom.x, mashroom.y, mashroom.w, mashroom.h)
                    || isCollision(npc1.x, npc1.y, npc1.w, npc1.h, brush.x, brush.y, brush.w, brush.h)
                    || isCollision(npc1.x, npc1.y, npc1.w, npc1.h, wood.x, wood.y, wood.w, wood.h))
                    {
                        collision2 = true;
                    }
                    else // NPC1 Random spawn texture
                    {
                        NPC_position = rand() % 4;
                        switch (NPC_position)
                        {
                        case 0:
                            npc1Texture = npc1Up;
                            break;
                        case 1:
                            npc1Texture = npc1Down;
                            break;
                        case 2:
                            npc1Texture = npc1Left;
                            break;
                        case 3:
                            npc1Texture = npc1Right;
                            break;
                        
                        default:
                            break;
                        }

                        collision2 = false;
                        
                    }
            }
            collision2 = true;    
        }

        if((npc2Texture == npc2DeadLeft || npc2Texture == npc2DeadRight || npc2Texture == npc2DeadUp || npc2Texture == npc2DeadDown) && time == 100)
        {
            while(collision)
            {
                int randX = rand() % (SCREEN_WIDTH-75);
                int randY = rand() % (SCREEN_HEIGHT-250);
                npc2.x = randX;
                npc2.y = randY;

                if(isCollision(npc2.x, npc2.y, npc2.w, npc2.h, player.x, player.y, player.w, player.h) 
                || isCollision(npc2.x, npc2.y, npc2.w, npc2.h, mashroom.x, mashroom.y, mashroom.w, mashroom.h)
                || isCollision(npc2.x, npc2.y, npc2.w, npc2.h, brush.x, brush.y, brush.w, brush.h)
                || isCollision(npc2.x, npc2.y, npc2.w, npc2.h, wood.x, wood.y, wood.w, wood.h))
                {
                    collision = true;
                }
                else // NPC2 Random spawn texture
                {
                    NPC_position = rand() % 4;
                        switch (NPC_position)
                        {
                        case 0:
                            npc2Texture = npc2Up;
                            break;
                        case 1:
                            npc2Texture = npc2Down;
                            break;
                        case 2:
                            npc2Texture = npc2Left;
                            break;
                        case 3:
                            npc2Texture = npc2Right;
                            break;
                        
                        default:
                            break;
                        }
                        collision = false;
                }
            }
            collision = true;
        }

        

        SDL_RenderCopy(renderer, currentTexture, NULL, &player);
        SDL_RenderCopy(renderer, npc1Texture, NULL, &npc1);
        SDL_RenderCopy(renderer, npc2Texture, NULL, &npc2);
        SDL_RenderCopy(renderer, score_texture, NULL, &score_texture_rect);
        SDL_RenderCopy(renderer, health_texture, NULL, &health_texture_rect);
        if(score == 150)
        {
            SDL_RenderCopy(renderer, win_texture, NULL, &win_texture_rect);
            SDL_RenderPresent(renderer);
            SDL_Delay(2000);
            menu = true;
            score = 0;
        }
        else
            SDL_RenderPresent(renderer);
        time++;
        SDL_Delay(16);
    }    
    // Destroy map
    SDL_DestroyTexture(currentMap);
    SDL_DestroyTexture(image);

    // Destroy NPC1 Texture
    SDL_DestroyTexture(npc1Texture);
    SDL_DestroyTexture(npc1Up);
    SDL_DestroyTexture(npc1Down);
    SDL_DestroyTexture(npc1Left);
    SDL_DestroyTexture(npc1Right);
    SDL_DestroyTexture(npc1DeadLeft);
    SDL_DestroyTexture(npc1DeadRight);
    SDL_DestroyTexture(npc1DeadUp);
    SDL_DestroyTexture(npc1DeadDown);

    // Destroy NPC2 Texture
    SDL_DestroyTexture(npc2Texture);
    SDL_DestroyTexture(npc2Up);
    SDL_DestroyTexture(npc2Down);
    SDL_DestroyTexture(npc2Left);
    SDL_DestroyTexture(npc2Right);
    SDL_DestroyTexture(npc2DeadDown);
    SDL_DestroyTexture(npc2DeadLeft);
    SDL_DestroyTexture(npc2DeadRight);
    SDL_DestroyTexture(npc2DeadUp);

    // Destroy PLAYER Texture
    SDL_DestroyTexture(currentTexture);
    SDL_DestroyTexture(playerUp);
    SDL_DestroyTexture(playerDown);
    SDL_DestroyTexture(playerLeft);
    SDL_DestroyTexture(playerRight);
    SDL_DestroyTexture(playerDeadDown);
    SDL_DestroyTexture(playerDeadLeft);
    SDL_DestroyTexture(playerDeadRight);
    SDL_DestroyTexture(playerDeadUp);

    // Destroy Bullet Texture
    SDL_DestroyTexture(bulletTexture);

    //Destroy statistics
    SDL_DestroyTexture(score_texture);
    SDL_DestroyTexture(health_texture);
    SDL_DestroyTexture(win_texture);

    //Destroy Menu Screen
    SDL_DestroyTexture(startScreen);

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_FreeSurface(scores);
    SDL_FreeSurface(health);
    SDL_FreeSurface(win);
    
    TTF_Quit();
    IMG_Quit();
    SDL_Quit();

    return 0;
}