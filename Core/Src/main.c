/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "ssd1306.h"
#include "ssd1306_fonts.h"
#include <stdio.h>  // sprintf için
#include <stdlib.h> // Rastgele sayı üretmek için
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define BRICK_ROWS 4
#define BRICK_COLS 8
#define BRICK_WIDTH 14
#define BRICK_HEIGHT 6
#define BRICK_PADDING 2
#define BRICK_START_Y 10    // Tuğlaların başlangıç Y pozisyonu

// Oyun sabitleri
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define PADDLE_START_Y 58
#define BALL_RADIUS 2

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
I2C_HandleTypeDef hi2c2;

UART_HandleTypeDef huart2;

/* USER CODE BEGIN PV */
//Game situation
typedef enum {
    GAME_MENU,
    GAME_PLAYING,
    GAME_PAUSED,
    GAME_OVER,
    LEVEL_COMPLETE
} GameState;

GameState gameState = GAME_MENU;

// UART
uint8_t rx_data;

// Ball value
int ballX = 64;
int ballY = 45;
int dirX = 2;
int dirY = -2;
int baseSpeed = 3;


// Paddle value
int paddleX = 52;
const int paddleW = 24;
const int paddleH = 3;
const int paddleY = PADDLE_START_Y;

// Bricks
uint8_t bricks[BRICK_ROWS][BRICK_COLS];


int score = 0;
int level = 1;
int lives = 3;
int highScore = 0;


uint8_t ballStuck = 1;


/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_I2C2_Init(void);
static void MX_USART2_UART_Init(void);

/* USER CODE BEGIN PFP */
void InitBricks(int levelNum);
void ResetBall(void);
void CheckBrickCollision(void);
void DrawGame(void);
void DrawHearts(int count);
void DrawMenu(void);
void DrawGameOver(void);
void DrawLevelComplete(void);
int CountRemainingBricks(void);
void UpdateBallSpeed(void);
void ResetGame(void);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/

/* USER CODE BEGIN 0 */
void InitBricks(int levelNum) {
    for(int i = 0; i < BRICK_ROWS; i++) {
        for(int j = 0; j < BRICK_COLS; j++) {
            if(levelNum == 1) {
                // Level 1
                bricks[i][j] = 1;
            }
            else if(levelNum == 2) {
                // Level 2 - Dama
                bricks[i][j] = (i + j) % 2;
            }
            else if(levelNum == 3) {
                // Level 3 - Pyramid
                if(i == 0) bricks[i][j] = 1;
                else if(i == 1) bricks[i][j] = (j >= 1 && j <= 6) ? 1 : 0;
                else if(i == 2) bricks[i][j] = (j >= 2 && j <= 5) ? 1 : 0;
                else bricks[i][j] = (j >= 3 && j <= 4) ? 1 : 0;
            }
            else {
                // Level 4+: more faster
                bricks[i][j] = 1;
            }
        }
    }
}


void UpdateBallSpeed(void) {

    baseSpeed = 3 + (level - 1);  // Level 1: 2, Level 2: 3, Level 3: 4...

    // Maks speed
    if(baseSpeed > 5) baseSpeed = 5;


    if(dirX > 0) dirX = baseSpeed;
    else if(dirX < 0) dirX = -baseSpeed;

    if(dirY > 0) dirY = baseSpeed;
    else if(dirY < 0) dirY = -baseSpeed;
}


//Ball reset
void ResetBall(void) {
    ballX = paddleX + paddleW / 2;
    ballY = paddleY - 5;
    UpdateBallSpeed();
    //first move
    dirY = -baseSpeed;
    dirX = baseSpeed;
    ballStuck = 1;
}


void ResetGame(void) {
    score = 0;
    lives = 3;
    level = 1;
    baseSpeed = 2;
    paddleX = (SCREEN_WIDTH - paddleW) / 2;
    InitBricks(level);
    ResetBall();
    gameState = GAME_PLAYING;
}


void CheckBrickCollision(void) {
    for(int i = 0; i < BRICK_ROWS; i++) {
        for(int j = 0; j < BRICK_COLS; j++) {
            if(bricks[i][j] == 1) {
                int brickX = j * (BRICK_WIDTH + BRICK_PADDING) + 2;
                int brickY = i * (BRICK_HEIGHT + BRICK_PADDING) + BRICK_START_Y;
                int ballLeft = ballX - BALL_RADIUS;
                int ballRight = ballX + BALL_RADIUS;
                int ballTop = ballY - BALL_RADIUS;
                int ballBottom = ballY + BALL_RADIUS;

                int brickLeft = brickX;
                int brickRight = brickX + BRICK_WIDTH;
                int brickTop = brickY;
                int brickBottom = brickY + BRICK_HEIGHT;


                if(ballRight >= brickLeft && ballLeft <= brickRight &&
                   ballBottom >= brickTop && ballTop <= brickBottom) {


                    bricks[i][j] = 0;
                    score += 10 * level;


                    int ballCenterX = ballX;
                    int ballCenterY = ballY;
                    int brickCenterX = brickX + BRICK_WIDTH / 2;
                    int brickCenterY = brickY + BRICK_HEIGHT / 2;

                    int dx = ballCenterX - brickCenterX;
                    int dy = ballCenterY - brickCenterY;

                    if(abs(dx) > abs(dy)) {

                        dirX = -dirX;
                    } else {

                        dirY = -dirY;
                    }

                    return;
                }
            }
        }
    }
}


int CountRemainingBricks(void) {
    int count = 0;
    for(int i = 0; i < BRICK_ROWS; i++) {
        for(int j = 0; j < BRICK_COLS; j++) {
            if(bricks[i][j] == 1) count++;
        }
    }
    return count;
}


void DrawHearts(int count) {
    for(int i = 0; i < count; i++) {

        int startX = 100 + (i * 8);
        int startY = 2;


        ssd1306_DrawPixel(startX+1, startY,   White); ssd1306_DrawPixel(startX+3, startY,   White);
        ssd1306_DrawPixel(startX,   startY+1, White); ssd1306_DrawPixel(startX+2, startY+1, White); ssd1306_DrawPixel(startX+4, startY+1, White);
        ssd1306_DrawPixel(startX,   startY+2, White); ssd1306_DrawPixel(startX+4, startY+2, White);
        ssd1306_DrawPixel(startX+1, startY+3, White); ssd1306_DrawPixel(startX+3, startY+3, White);
        ssd1306_DrawPixel(startX+2, startY+4, White);
    }
}


void DrawGame(void) {
    ssd1306_Fill(Black);


    for(int i = 0; i < BRICK_ROWS; i++) {
        for(int j = 0; j < BRICK_COLS; j++) {
            if(bricks[i][j] == 1) {
                int brickX = j * (BRICK_WIDTH + BRICK_PADDING) + 2;
                int brickY = i * (BRICK_HEIGHT + BRICK_PADDING) + BRICK_START_Y;


                for(int y = brickY; y < brickY + BRICK_HEIGHT; y++) {
                    for(int x = brickX; x < brickX + BRICK_WIDTH; x++) {
                        ssd1306_DrawPixel(x, y, White);
                    }
                }
            }
        }
    }


    char scoreText[16];
    sprintf(scoreText, "S:%d L:%d", score, level);
    ssd1306_SetCursor(0, 0);
    ssd1306_WriteString(scoreText, Font_6x8, White);


    ssd1306_SetCursor(90, 0);
    DrawHearts(lives);



    for(int y = paddleY; y < paddleY + paddleH; y++) {
        for(int x = paddleX; x < paddleX + paddleW; x++) {
            ssd1306_DrawPixel(x, y, White);
        }
    }


    ssd1306_DrawCircle(ballX, ballY, BALL_RADIUS, White);

    ssd1306_UpdateScreen();
}




void DrawMenu(void) {
    ssd1306_Fill(Black);
    ssd1306_SetCursor(8, 10);
    ssd1306_WriteString("BRICK BREAKER", Font_7x10, White);

    ssd1306_SetCursor(20, 30);
    ssd1306_WriteString("'W' BASLAT", Font_6x8, White);

    ssd1306_SetCursor(15, 45);
    ssd1306_WriteString("A/D HAREKET", Font_6x8, White);


    if(highScore > 0) {
        char hsText[20];
        sprintf(hsText, "REKOR:%d", highScore);
        ssd1306_SetCursor(25, 55);
        ssd1306_WriteString(hsText, Font_6x8, White);
    }

    ssd1306_UpdateScreen();
}




void DrawGameOver(void) {
    ssd1306_Fill(Black);

    ssd1306_SetCursor(15, 10);
    ssd1306_WriteString("GAME OVER :)", Font_7x10, White);

    char scoreText[32];
    sprintf(scoreText, "Skor: %d", score);
    ssd1306_SetCursor(25, 30);
    ssd1306_WriteString(scoreText, Font_7x10, White);

    char levelText[32];
    sprintf(levelText, "Level: %d", level);
    ssd1306_SetCursor(30, 42);
    ssd1306_WriteString(levelText, Font_6x8, White);

    ssd1306_SetCursor(10, 54);
    ssd1306_WriteString("W - TEKRAR", Font_6x8, White);

    ssd1306_UpdateScreen();
}




void DrawLevelComplete(void) {
    ssd1306_Fill(Black);

    ssd1306_SetCursor(10, 15);
    ssd1306_WriteString("LEVEL COMPLETED!", Font_7x10, White);

    char levelText[32];
    sprintf(levelText, "Level %d->%d", level, level + 1);
    ssd1306_SetCursor(20, 35);
    ssd1306_WriteString(levelText, Font_7x10, White);

    char speedText[32];
    sprintf(speedText, "HIZ ARTIRILDI!:%d", baseSpeed);
    ssd1306_SetCursor(25, 50);
    ssd1306_WriteString(speedText, Font_6x8, White);

    ssd1306_UpdateScreen();
}

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_I2C2_Init();
  MX_USART2_UART_Init();
  /* USER CODE BEGIN 2 */

    ssd1306_Init();
    srand(HAL_GetTick());


    InitBricks(1);


    DrawMenu();


    HAL_UART_Receive_IT(&huart2, &rx_data, 1);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
	  if(gameState == GAME_MENU) {
	            HAL_Delay(100);
	        }
	        else if(gameState == GAME_PLAYING) {

	            if(ballStuck) {
	                ballX = paddleX + paddleW / 2;
	                ballY = paddleY - 5;
	            }
	            else {

	                ballX += dirX;
	                ballY += dirY;


	                if(ballX - BALL_RADIUS <= 0) {
	                    ballX = BALL_RADIUS;
	                    dirX = abs(dirX);
	                }
	                if(ballX + BALL_RADIUS >= SCREEN_WIDTH) {
	                    ballX = SCREEN_WIDTH - BALL_RADIUS;
	                    dirX = -abs(dirX);
	                }


	                if(ballY - BALL_RADIUS <= 8) {
	                    ballY = 8 + BALL_RADIUS;
	                    dirY = abs(dirY);
	                }


	                if(ballY + BALL_RADIUS >= paddleY &&
	                   ballY - BALL_RADIUS <= paddleY + paddleH) {
	                    if(ballX >= paddleX && ballX <= (paddleX + paddleW)) {

	                        dirY = -abs(dirY);
	                        ballY = paddleY - BALL_RADIUS - 1;

	                        int randomOffset = (rand() % 3) - 1;


	                        int hitPos = ballX - paddleX;
	                        if(hitPos < paddleW / 3) {

								dirX = -baseSpeed + randomOffset;
	                        }
							else if(hitPos > 2 * paddleW / 3) {

								dirX = baseSpeed + randomOffset;
							}
							else {

								if(dirX > 0) dirX = baseSpeed + randomOffset;
								else dirX = -baseSpeed + randomOffset;
							}

						    if(dirX == 0) dirX = (rand() % 2 == 0) ? 1 : -1;
	                    }
	                }


	                CheckBrickCollision();


	                if(ballY > SCREEN_HEIGHT) {
	                    lives--;

	                    if(lives <= 0) {

	                        gameState = GAME_OVER;
	                        HAL_Delay(1000);


	                        if(score > highScore) {
	                            highScore = score;
	                        }

	                        DrawGameOver();
	                        HAL_Delay(500);
	                    }
	                    else {

	                        ResetBall();
	                        HAL_Delay(1000);
	                    }
	                }


	                if(CountRemainingBricks() == 0) {
	                    gameState = LEVEL_COMPLETE;
	                    DrawLevelComplete();
	                    HAL_Delay(2000);


	                    level++;
	                    if(level > 3) {
	                        level = 1;
	                    }


	                    InitBricks(level);
	                    UpdateBallSpeed();
	                    ResetBall();

	                    gameState = GAME_PLAYING;
	                }
	            }

	            if(gameState == GAME_PLAYING) {
	                    DrawGame();
	                    HAL_Delay(30);
	                }
	            HAL_Delay(30);
	        }
	        else if(gameState == GAME_OVER) {
	            HAL_Delay(100);
	        }
	        else if(gameState == LEVEL_COMPLETE) {
	            HAL_Delay(100);
	        }
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 16;
  RCC_OscInitStruct.PLL.PLLN = 336;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV4;
  RCC_OscInitStruct.PLL.PLLQ = 4;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief I2C2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_I2C2_Init(void)
{

  /* USER CODE BEGIN I2C2_Init 0 */

  /* USER CODE END I2C2_Init 0 */

  /* USER CODE BEGIN I2C2_Init 1 */

  /* USER CODE END I2C2_Init 1 */
  hi2c2.Instance = I2C2;
  hi2c2.Init.ClockSpeed = 100000;
  hi2c2.Init.DutyCycle = I2C_DUTYCYCLE_2;
  hi2c2.Init.OwnAddress1 = 0;
  hi2c2.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
  hi2c2.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
  hi2c2.Init.OwnAddress2 = 0;
  hi2c2.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
  hi2c2.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
  if (HAL_I2C_Init(&hi2c2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN I2C2_Init 2 */

  /* USER CODE END I2C2_Init 2 */

}

/**
  * @brief USART2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART2_UART_Init(void)
{

  /* USER CODE BEGIN USART2_Init 0 */

  /* USER CODE END USART2_Init 0 */

  /* USER CODE BEGIN USART2_Init 1 */

  /* USER CODE END USART2_Init 1 */
  huart2.Instance = USART2;
  huart2.Init.BaudRate = 115200;
  huart2.Init.WordLength = UART_WORDLENGTH_8B;
  huart2.Init.StopBits = UART_STOPBITS_1;
  huart2.Init.Parity = UART_PARITY_NONE;
  huart2.Init.Mode = UART_MODE_TX_RX;
  huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart2.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART2_Init 2 */

  /* USER CODE END USART2_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart) {
    if(huart->Instance == USART2) {

        if(gameState == GAME_MENU) {
            if(rx_data == 'w' || rx_data == 'W') {
                ResetGame();
            }
        }
        else if(gameState == GAME_PLAYING) {

            if(rx_data == 'a' || rx_data == 'A') {
                if(paddleX > 0) {
                    paddleX -= 10;
                    if(paddleX < 0) paddleX = 0;
                }
            }
            else if(rx_data == 'd' || rx_data == 'D') {
                if(paddleX < (SCREEN_WIDTH - paddleW)) {
                    paddleX += 10;
                    if(paddleX > (SCREEN_WIDTH - paddleW)) {
                        paddleX = SCREEN_WIDTH - paddleW;
                    }
                }
            }

            else if(rx_data == ' ' || rx_data == 'w' || rx_data == 'W') {
                if(ballStuck) {
                    ballStuck = 0;
                }
            }

            else if(rx_data == 'p' || rx_data == 'P') {
                gameState = GAME_PAUSED;
            }
        }
        else if(gameState == GAME_OVER) {
            if(rx_data == 'w' || rx_data == 'W') {
                gameState = GAME_MENU;
                DrawMenu();
            }
        }
        else if(gameState == GAME_PAUSED) {
            if(rx_data == 'p' || rx_data == 'P') {
                gameState = GAME_PLAYING;
            }
        }

        HAL_UART_Receive_IT(&huart2, &rx_data, 1);
    }
}
/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
