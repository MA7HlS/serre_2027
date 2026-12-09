
#ifndef LCD_H
#define LCD_H

#include "main.h"

#define LCD_COLS 16
#define LCD_ROWS 2

void lcd_init(void);
void lcd_clear(void);
int lcd_set_cursor(uint8_t row, uint8_t col);   /* 0 si OK, -1 si hors écran */
void lcd_write_char(char c);
int lcd_write_string(const char *text);         /* 0 si OK, -1 si text == NULL */
int lcd_write_line(uint8_t row, const char *text);  /* texte coupé à 16 caractères, complété par des espaces */

#endif /* LCD_H */
