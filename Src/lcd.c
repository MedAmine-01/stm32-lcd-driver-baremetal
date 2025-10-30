/*
 * lcd.c
 *
 *  Created on: Oct 28, 2025
 *      Author: user
 */

#include "lcd.h"

#define GPIO_PIN_0                	0U
#define GPIO_PIN_1                	1U
#define GPIO_PIN_2                	2U
#define GPIO_PIN_3                	3U
#define GPIO_PIN_4                	4U
#define GPIO_PIN_5                	5U
#define GPIO_PIN_6                	6U
#define GPIO_PIN_7                	7U
#define GPIO_PIN_8                	8U
#define GPIO_PIN_9                	9U
#define GPIO_PIN_10               	10U
#define GPIO_PIN_11               	11U
#define GPIO_PIN_12               	12U
#define GPIO_PIN_13               	13U
#define GPIO_PIN_14               	14U
#define GPIO_PIN_15               	15U


#define SPI					SPI5
#define LCD_SCL_PORT		GPIOF
#define LCD_SCL_PIN			GPIO_PIN_7
#define LCD_SDA_PORT		GPIOF
#define LCD_SDA_PIN			GPIO_PIN_9
#define LCD_RESX_PORT		GPIOA
#define LCD_RESX_PIN		GPIO_PIN_7
#define LCD_CSX_PORT		GPIOC
#define LCD_CSX_PIN			GPIO_PIN_2
#define LCD_DCX_PORT		GPIOD
#define LCD_DCX_PIN			13U

#define LCD_DATA_R2			GPIO_PIN_10
#define LCD_DATA_R3			GPIO_PIN_0
#define LCD_DATA_R4			GPIO_PIN_11
#define LCD_DATA_R5			GPIO_PIN_12
#define LCD_DATA_R6			GPIO_PIN_1
#define LCD_DATA_R7			GPIO_PIN_6

#define LCD_DATA_G2			GPIO_PIN_6
#define LCD_DATA_G3			GPIO_PIN_10
#define LCD_DATA_G4			GPIO_PIN_10
#define LCD_DATA_G5			GPIO_PIN_11
#define LCD_DATA_G6			GPIO_PIN_7
#define LCD_DATA_G7			GPIO_PIN_3

#define LCD_DATA_B2			GPIO_PIN_6
#define LCD_DATA_B3			GPIO_PIN_11
#define LCD_DATA_B4			GPIO_PIN_12
#define LCD_DATA_B5			GPIO_PIN_8
#define LCD_DATA_B6			GPIO_PIN_8
#define LCD_DATA_B7			GPIO_PIN_9

#define LCD_HSYNC_PIN		GPIO_PIN_6
#define LCD_VSYNC_PIN		GPIO_PIN_4
#define LCD_DE_PIN			GPIO_PIN_10
#define LCD_DOTCLOCK_PIN	GPIO_PIN_7

#define LCD_DATA_R2_PORT	GPIOC
#define LCD_DATA_R3_PORT	GPIOB
#define LCD_DATA_R4_PORT	GPIOA
#define LCD_DATA_R5_PORT	GPIOA
#define LCD_DATA_R6_PORT	GPIOB
#define LCD_DATA_R7_PORT	GPIOG

#define LCD_DATA_G2_PORT	GPIOA
#define LCD_DATA_G3_PORT	GPIOG
#define LCD_DATA_G4_PORT	GPIOB
#define LCD_DATA_G5_PORT	GPIOB
#define LCD_DATA_G6_PORT	GPIOC
#define LCD_DATA_G7_PORT	GPIOD

#define LCD_DATA_B2_PORT	GPIOD
#define LCD_DATA_B3_PORT	GPIOG
#define LCD_DATA_B4_PORT	GPIOG
#define LCD_DATA_B5_PORT	GPIOA
#define LCD_DATA_B6_PORT	GPIOB
#define LCD_DATA_B7_PORT	GPIOB

#define LCD_HSYNC_PORT		GPIOC
#define LCD_VSYNC_PORT		GPIOA
#define LCD_DE_PORT			GPIOF
#define LCD_DOTCLOCK_PORT	GPIOG


#define LCD_RESX_HIGH()		REG_SET_BIT(LCD_RESX_PORT->ODR, LCD_RESX_PIN)
#define LCD_RESX_LOW()		REG_CLR_BIT(LCD_RESX_PORT->ODR, LCD_RESX_PIN)

#define LCD_CSX_HIGH()		REG_SET_BIT(LCD_CSX_PORT->ODR, LCD_CSX_PIN)
#define LCD_CSX_LOW()		REG_CLR_BIT(LCD_CSX_PORT->ODR, LCD_CSX_PIN)

#define LCD_DCX_HIGH()		REG_SET_BIT(LCD_DCX_PORT->ODR, LCD_DCX_PIN)
#define LCD_DCX_LOW()		REG_CLR_BIT(LCD_DCX_PORT->ODR, LCD_DCX_PIN)

#define MADCTL_MY 0x80  ///< Bottom to top
#define MADCTL_MX 0x40  ///< Right to left
#define MADCTL_MV 0x20  ///< Reverse Mode
#define MADCTL_ML 0x10  ///< LCD refresh Bottom to top
#define MADCTL_RGB 0x00 ///< Red-Green-Blue pixel order
#define MADCTL_BGR 0x08 ///< Blue-Green-Red pixel order
#define MADCTL_MH 0x04  ///< LCD refresh right to left




GPIO_TypeDef *ltdc_io_ports[] = {
		LCD_DATA_R2_PORT,
		LCD_DATA_R3_PORT,
		LCD_DATA_R4_PORT,
		LCD_DATA_R5_PORT,
		LCD_DATA_R6_PORT,
		LCD_DATA_R7_PORT,
		LCD_DATA_G2_PORT,
		LCD_DATA_G3_PORT,
		LCD_DATA_G4_PORT,
		LCD_DATA_G5_PORT,
		LCD_DATA_G6_PORT,
		LCD_DATA_G7_PORT,
		LCD_DATA_B2_PORT,
		LCD_DATA_B3_PORT,
		LCD_DATA_B4_PORT,
		LCD_DATA_B5_PORT,
		LCD_DATA_B6_PORT,
		LCD_DATA_B7_PORT,
		LCD_HSYNC_PORT,
		LCD_VSYNC_PORT,
		LCD_DE_PORT,
		LCD_DOTCLOCK_PORT
};

const uint8_t ltdc_pins[] = {
		LCD_DATA_R2,
		LCD_DATA_R3,
		LCD_DATA_R4,
		LCD_DATA_R5,
		LCD_DATA_R6,
		LCD_DATA_R7,
		LCD_DATA_G2,
		LCD_DATA_G3,
		LCD_DATA_G4,
		LCD_DATA_G5,
		LCD_DATA_G6,
		LCD_DATA_G7,
		LCD_DATA_B2,
		LCD_DATA_B3,
		LCD_DATA_B4,
		LCD_DATA_B5,
		LCD_DATA_B6,
		LCD_DATA_B7,
		LCD_HSYNC_PIN,
		LCD_VSYNC_PIN,
		LCD_DE_PIN,
		LCD_DOTCLOCK_PIN
};

#define LCD_TOTAL_PINS (sizeof(ltdc_pins)/sizeof(ltdc_pins[0]))

const uint8_t total_ltdc_pins = LCD_TOTAL_PINS;

void LCD_Init(void);
void LCD_Pin_Init(void );
void LCD_SPI_Init(void );
void LCD_Reset(void );
void LCD_SPI_Enable(void);
void LCD_Config(void );
void LCD_Write_Cmd(uint8_t cmd);
void LCD_Write_Data(uint8_t *buffer, uint32_t length);




void LCD_Init(void){
	LCD_Pin_Init();
	LCD_SPI_Init();
	LCD_SPI_Enable();
	LCD_Reset();
	LCD_Config();
}


void LCD_Pin_Init(void){
	RCC_TypeDef *pRCC = RCC;
	GPIO_TypeDef *pGPIOA = GPIOA;
	GPIO_TypeDef *pGPIOC = GPIOC;
	GPIO_TypeDef *pGPIOD = GPIOD;
	GPIO_TypeDef *pGPIOF = GPIOF;

	REG_SET_BIT(pRCC->AHB1ENR,RCC_AHB1ENR_GPIOAEN_Pos);
	REG_SET_BIT(pRCC->AHB1ENR,RCC_AHB1ENR_GPIOCEN_Pos);
	REG_SET_BIT(pRCC->AHB1ENR,RCC_AHB1ENR_GPIODEN_Pos);
	REG_SET_BIT(pRCC->AHB1ENR,RCC_AHB1ENR_GPIOFEN_Pos);

	//RESX
	REG_SET_VAL(pGPIOA->MODER,0x1U,0x3,(LCD_RESX_PIN * 2U));
	REG_CLR_BIT(pGPIOA->OTYPER,LCD_RESX_PIN);
	REG_SET_VAL(pGPIOA->OSPEEDR,2U,0x3U,(LCD_RESX_PIN * 2U));


	//CSX
	REG_SET_VAL(pGPIOC->MODER,0x1U,0x3,(LCD_CSX_PIN * 2U));
	REG_CLR_BIT(pGPIOC->OTYPER,LCD_CSX_PIN);
	REG_SET_VAL(pGPIOC->OSPEEDR,2U,0x3U,(LCD_CSX_PIN * 2U));

	//D/CX
	REG_SET_VAL(pGPIOD->MODER,0x1U,0x3,(LCD_DCX_PIN * 2U));
	REG_CLR_BIT(pGPIOD->OTYPER,LCD_DCX_PIN);
	REG_SET_VAL(pGPIOD->OSPEEDR,2U,0x3U,(LCD_DCX_PIN * 2U));

	//SPI_CLK(PF7)
	REG_SET_VAL(pGPIOF->MODER,2U,0x3U,(LCD_SCL_PIN * 2U));
	REG_CLR_BIT(pGPIOF->OTYPER,LCD_SCL_PIN);
	REG_SET_VAL(pGPIOF->OSPEEDR,2U,0x3U,(LCD_SCL_PIN * 2U));
	REG_SET_VAL(pGPIOF->AFR[0],5U,0xFU,(LCD_SCL_PIN * 4U));

	//SPI_SDA(PF9)
	REG_SET_VAL(pGPIOF->MODER,2U,0x3U,(LCD_SDA_PIN * 2U));
	REG_CLR_BIT(pGPIOF->OTYPER,LCD_SDA_PIN);
	REG_SET_VAL(pGPIOF->OSPEEDR,2U,0x3U,(LCD_SDA_PIN * 2U));
	REG_SET_VAL(pGPIOF->AFR[1],5U,0xFU,((LCD_SDA_PIN % 8) * 4U));

	//CSX = HIGH
	REG_SET_BIT(pGPIOC->ODR,LCD_CSX_PIN);
	//RESX = HIGH
	REG_SET_BIT(pGPIOA->ODR,LCD_RESX_PIN);
	//D/CX = HIGH
	REG_SET_BIT(pGPIOD->ODR,LCD_DCX_PIN);

	REG_CLR_BIT(pGPIOD->ODR,LCD_SCL_PIN);
	REG_CLR_BIT(pGPIOD->ODR,LCD_SDA_PIN);


}

void LCD_SPI_Enable(void)
{
	SPI_TypeDef *pSPI = SPI;
	REG_SET_BIT(pSPI->CR1,SPI_CR1_SPE_Pos);
}

void LCD_SPI_Init(void){
	SPI_TypeDef *pSPI = SPI;
	RCC_TypeDef *pRCC = RCC;

	REG_SET_BIT(pRCC->APB2ENR,RCC_APB2ENR_SPI5EN_Pos);

	REG_SET_BIT(pSPI->CR1,SPI_CR1_MSTR_Pos);
	REG_SET_BIT(pSPI->CR1,SPI_CR1_BIDIMODE_Pos);
	REG_SET_BIT(pSPI->CR1,SPI_CR1_BIDIOE_Pos);
	REG_SET_BIT(pSPI->CR1,SPI_CR1_BIDIOE_Pos);
	REG_CLR_BIT(pSPI->CR1,SPI_CR1_DFF_Pos);
	REG_SET_BIT(pSPI->CR1,SPI_CR1_SSM_Pos);
	REG_SET_BIT(pSPI->CR1,SPI_CR1_SSI_Pos);
	REG_CLR_BIT(pSPI->CR1,SPI_CR1_LSBFIRST_Pos);
	REG_SET_VAL(pSPI->CR1,0x3U,0x7U,SPI_CR1_BR_Pos);
	REG_CLR_BIT(pSPI->CR1,SPI_CR1_CPOL_Pos);
	REG_CLR_BIT(pSPI->CR1,SPI_CR1_CPHA_Pos);
	REG_CLR_BIT(pSPI->CR2,SPI_CR2_FRF_Pos);

}
void LCD_Reset(void){
	LCD_RESX_LOW();
	for(uint32_t i=0; i < (0xFFFFU * 20U); i++);
	LCD_RESX_HIGH();
	for(uint32_t i=0; i < (0xFFFFU * 20U); i++);
}
void LCD_Config(void){
	uint8_t params[15];
		LCD_Write_Cmd(ILI9341_SWRESET);
		LCD_Write_Cmd(ILI9341_POWERB);
		params[0] = 0x00;
		params[1] = 0xD9;
		params[2] = 0x30;
		LCD_Write_Data(params, 3);

		LCD_Write_Cmd(ILI9341_POWER_SEQ);
		params[0]= 0x64;
		params[1]= 0x03;
		params[2]= 0X12;
		params[3]= 0X81;
		LCD_Write_Data(params, 4);

		LCD_Write_Cmd(ILI9341_DTCA);
		params[0]= 0x85;
		params[1]= 0x10;
		params[2]= 0x7A;
		LCD_Write_Data(params, 3);

		LCD_Write_Cmd(ILI9341_POWERA);
		params[0]= 0x39;
		params[1]= 0x2C;
		params[2]= 0x00;
		params[3]= 0x34;
		params[4]= 0x02;
		LCD_Write_Data(params, 5);

		LCD_Write_Cmd(ILI9341_PRC);
		params[0]= 0x20;
		LCD_Write_Data(params, 1);

		LCD_Write_Cmd(ILI9341_DTCB);
		params[0]= 0x00;
		params[1]= 0x00;
		LCD_Write_Data(params, 2);

		LCD_Write_Cmd(ILI9341_POWER1);
		params[0]= 0x1B;
		LCD_Write_Data(params, 1);

		LCD_Write_Cmd(ILI9341_POWER2);
		params[0]= 0x12;
		LCD_Write_Data(params, 1);

		LCD_Write_Cmd(ILI9341_VCOM1);
		params[0]= 0x08;
		params[1]= 0x26;
		LCD_Write_Data(params, 2);

		LCD_Write_Cmd(ILI9341_VCOM2);
		params[0]= 0XB7;
		LCD_Write_Data(params, 1);


		LCD_Write_Cmd(ILI9341_PIXEL_FORMAT);
		params[0]= 0x55; //select RGB565
		LCD_Write_Data(params, 1);

		LCD_Write_Cmd(ILI9341_FRMCTR1);
		params[0]= 0x00;
		params[1]= 0x1B;//frame rate = 70
		LCD_Write_Data(params, 2);

		LCD_Write_Cmd(ILI9341_DFC);    // Display Function Control
		params[0]= 0x0A;
		params[1]= 0xA2;
		LCD_Write_Data(params, 2);

		LCD_Write_Cmd(ILI9341_3GAMMA_EN);    // 3Gamma Function Disable
		params[0]= 0x02;
		LCD_Write_Data(params, 1);

		LCD_Write_Cmd(ILI9341_GAMMA);
		params[0]= 0x01;
		LCD_Write_Data(params, 1);

		LCD_Write_Cmd(ILI9341_PGAMMA);    //Set Gamma
		params[0]= 0x0F;
		params[1]= 0x1D;
		params[2]= 0x1A;
		params[3]= 0x0A;
		params[4]= 0x0D;
		params[5]= 0x07;
		params[6]= 0x49;
		params[7]= 0X66;
		params[8]= 0x3B;
		params[9]= 0x07;
		params[10]= 0x11;
		params[11]= 0x01;
		params[12]= 0x09;
		params[13]= 0x05;
		params[14]= 0x04;
		LCD_Write_Data(params, 15);

		LCD_Write_Cmd(ILI9341_NGAMMA);
		params[0]= 0x00;
		params[1]= 0x18;
		params[2]= 0x1D;
		params[3]= 0x02;
		params[4]= 0x0F;
		params[5]= 0x04;
		params[6]= 0x36;
		params[7]= 0x13;
		params[8]= 0x4C;
		params[9]= 0x07;
		params[10]= 0x13;
		params[11]= 0x0F;
		params[12]= 0x2E;
		params[13]= 0x2F;
		params[14]= 0x05;
		LCD_Write_Data(params, 15);

		LCD_Write_Cmd(ILI9341_RGB_INTERFACE);
		params[0] = 0xC2; //Data is fetched during falling edge of DOTCLK
		LCD_Write_Data(params, 1);

		LCD_Write_Cmd(ILI9341_INTERFACE);
		params[0] = 0x00;
		params[1] = 0x00;
		params[2] = 0x06;
		LCD_Write_Data(params, 3);

		LCD_Write_Cmd(ILI9341_SLEEP_OUT); //Exit Sleep
		for(uint32_t i=0; i < (0xFFFFU * 20U); i++);
		for(uint32_t i=0; i < (0xFFFFU * 20U); i++);
		LCD_Write_Cmd(ILI9341_DISPLAY_ON); //display on

}

void LCD_Set_Orientation(int orientation)
{
	uint8_t params[4];

	if(orientation == LANDSCAPE){

		LCD_Write_Cmd(ILI9341_RASET); //page address set
		params[0]= 0x00;
		params[1]= 0x00;
		params[2]= 0x00;
		params[3]= 0xf0; //240 rows = 0xf0
		LCD_Write_Data(params, 4);

		LCD_Write_Cmd(ILI9341_CASET);
		params[0]= 0x00;
		params[1]= 0x00;
		params[2]= 0x01;
		params[3]= 0x40; //320 columns = 0x140
		LCD_Write_Data(params, 4);

		params[0] = MADCTL_MV | MADCTL_MY | MADCTL_BGR; /*Memory Access Control <Landscape setting>*/
	}else if(orientation == PORTRAIT){

		LCD_Write_Cmd(ILI9341_RASET); //page address set
		params[0]= 0x00;
		params[1]= 0x00;
		params[2]= 0x01;
		params[3]= 0x40; //320 rows = 0x140
		LCD_Write_Data(params, 4);

		LCD_Write_Cmd(ILI9341_CASET);
		params[0]= 0x00;
		params[1]= 0x00;
		params[2]= 0x00;
		params[3]= 0xf0; //240 columns = 0xf0
		LCD_Write_Data(params, 4);

		params[0] = MADCTL_MY| MADCTL_MX| MADCTL_BGR;  /* Memory Access Control <portrait setting> */
	}

	LCD_Write_Cmd(ILI9341_MAC);    // Memory Access Control command
	LCD_Write_Data(params, 1);
}

void LCD_Write_Cmd(uint8_t cmd)
{
	SPI_TypeDef *pSPI = SPI;
	LCD_CSX_LOW();
	LCD_DCX_LOW(); //DCX = 0 , for command
	while(!REG_READ_BIT(pSPI->SR,SPI_SR_TXE_Pos));
	REG_WRITE(pSPI->DR,cmd);
	while(!REG_READ_BIT(pSPI->SR,SPI_SR_TXE_Pos));
	while(REG_READ_BIT(pSPI->SR,SPI_SR_BSY_Pos));
	LCD_DCX_HIGH();
	LCD_CSX_HIGH();
}

void LCD_Write_Data(uint8_t *buffer, uint32_t length){
	SPI_TypeDef *pSPI = SPI;
		for(uint32_t i = 0 ; i < length ;i++){
			LCD_CSX_LOW();
			while(!REG_READ_BIT(pSPI->SR,SPI_SR_TXE_Pos));
			REG_WRITE(pSPI->DR,buffer[i]);
			while(!REG_READ_BIT(pSPI->SR,SPI_SR_TXE_Pos));
			while(REG_READ_BIT(pSPI->SR,SPI_SR_BSY_Pos));
			LCD_CSX_HIGH();
		}

}






