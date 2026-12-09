
#include "lcd.h"

#define CMD_CLEAR        0x01
#define CMD_ENTRY_MODE   0x06   /* curseur vers la droite             */
#define CMD_DISPLAY_OFF  0x08
#define CMD_DISPLAY_ON   0x0C   /* allumé, sans curseur               */
#define CMD_FUNCTION_SET 0x28   /* 4 bits, 2 lignes, caractères 5x8   */
#define CMD_SET_DDRAM    0x80   /* + adresse de la case               */
#define LINE_2_ADDRESS   0x40

#define SEND_COMMAND     0
#define SEND_DATA        1

static GPIO_TypeDef *const data_port[4] = {LCD_D4_GPIO_Port, LCD_D5_GPIO_Port,
                                           LCD_D6_GPIO_Port, LCD_D7_GPIO_Port};
static const uint16_t data_pin[4] = {LCD_D4_Pin, LCD_D5_Pin, LCD_D6_Pin, LCD_D7_Pin};

static void short_delay(void)
{
    volatile uint8_t i;

    for (i = 0; i < 20; i++)
    {
        __NOP();
    }
}

static void write_4_bits(uint8_t value)
{
    uint8_t i;

    for (i = 0; i < 4; i++)
    {
        if ((value & (1 << i)) != 0)
        {
            HAL_GPIO_WritePin(data_port[i], data_pin[i], GPIO_PIN_SET);
        }
        else
        {
            HAL_GPIO_WritePin(data_port[i], data_pin[i], GPIO_PIN_RESET);
        }
    }

    HAL_GPIO_WritePin(LCD_E_GPIO_Port, LCD_E_Pin, GPIO_PIN_SET);       /* impulsion sur E */
    short_delay();
    HAL_GPIO_WritePin(LCD_E_GPIO_Port, LCD_E_Pin, GPIO_PIN_RESET);
    short_delay();
}

static void send_byte(uint8_t value, uint8_t type)
{
    if (type == SEND_DATA)
    {
        HAL_GPIO_WritePin(LCD_RS_GPIO_Port, LCD_RS_Pin, GPIO_PIN_SET);
    }
    else
    {
        HAL_GPIO_WritePin(LCD_RS_GPIO_Port, LCD_RS_Pin, GPIO_PIN_RESET);
    }

    write_4_bits(value >> 4);       /* poids fort puis poids faible */
    write_4_bits(value & 0x0F);
    HAL_Delay(1);
}

void lcd_init(void)
{
    HAL_GPIO_WritePin(LCD_RS_GPIO_Port, LCD_RS_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(LCD_E_GPIO_Port, LCD_E_Pin, GPIO_PIN_RESET);
    HAL_Delay(50);                  /* attente mise sous tension (> 40 ms) */

    write_4_bits(0x03);             /* séquence d'init du HD44780 (datasheet) */
    HAL_Delay(5);
    write_4_bits(0x03);
    HAL_Delay(1);
    write_4_bits(0x03);
    HAL_Delay(1);
    write_4_bits(0x02);             /* passage en mode 4 bits */
    HAL_Delay(1);

    send_byte(CMD_FUNCTION_SET, SEND_COMMAND);
    send_byte(CMD_DISPLAY_OFF, SEND_COMMAND);
    lcd_clear();
    send_byte(CMD_ENTRY_MODE, SEND_COMMAND);
    send_byte(CMD_DISPLAY_ON, SEND_COMMAND);
}

void lcd_clear(void)
{
    send_byte(CMD_CLEAR, SEND_COMMAND);
    HAL_Delay(2);                   /* l'effacement dure environ 1,5 ms */
}

int lcd_set_cursor(uint8_t row, uint8_t col)
{
    uint8_t address = col;

    if ((row >= LCD_ROWS) || (col >= LCD_COLS))
    {
        return -1;
    }
    if (row == 1)
    {
        address = (uint8_t)(LINE_2_ADDRESS + col);
    }
    send_byte((uint8_t)(CMD_SET_DDRAM + address), SEND_COMMAND);
    return 0;
}

void lcd_write_char(char c)
{
    send_byte((uint8_t)c, SEND_DATA);
}

int lcd_write_string(const char *text)
{
    if (text == NULL)
    {
        return -1;
    }
    while (*text != '\0')
    {
        lcd_write_char(*text);
        text++;
    }
    return 0;
}

int lcd_write_line(uint8_t row, const char *text)
{
    uint8_t col = 0;

    if ((text == NULL) || (lcd_set_cursor(row, 0) != 0))
    {
        return -1;
    }
    while ((text[col] != '\0') && (col < LCD_COLS))
    {
        lcd_write_char(text[col]);
        col++;
    }
    while (col < LCD_COLS)          /* efface le reste de la ligne */
    {
        lcd_write_char(' ');
        col++;
    }
    return 0;
}
