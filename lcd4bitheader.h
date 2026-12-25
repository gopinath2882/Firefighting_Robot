#include <lpc21xx.h>
#include "delay.h"

#define LCD_D  (0x0F << 14)     // P0.14 - P0.17
#define RS     (1 << 8)
#define E      (1 << 9)

void LCD_INIT(void);
void LCD_COMMAND(unsigned char);
void LCD_DATA(unsigned char);
void LCD_STR(unsigned char *);
void LCD_SCROLL_TITLE(unsigned char *s);

void LCD_INIT(void)
{
    IODIR0 |= LCD_D | RS | E;

    delay_ms(20);               // CHANGED: LCD power-up wait

    LCD_COMMAND(0x02);          // CHANGED: switch to 4-bit first
    LCD_COMMAND(0x28);          // 4-bit, 2 line
    LCD_COMMAND(0x0C);          // display on
    LCD_COMMAND(0x06);          // entry mode
    LCD_COMMAND(0x01);          // clear
    LCD_COMMAND(0x80);
}

void LCD_COMMAND(unsigned char cmd)
{
    IOCLR0 = RS;                // CHANGED: RS low for both nibbles

    IOCLR0 = LCD_D;
    IOSET0 = (cmd & 0xF0) << 10;
    IOSET0 = E;
    delay_ms(2);
    IOCLR0 = E;

    IOCLR0 = LCD_D;
    IOSET0 = (cmd & 0x0F) << 14;
    IOSET0 = E;
    delay_ms(2);
    IOCLR0 = E;
}

void LCD_DATA(unsigned char data)
{
    IOSET0 = RS;                // CHANGED: RS high for both nibbles

    IOCLR0 = LCD_D;
    IOSET0 = (data & 0xF0) << 10;
    IOSET0 = E;
    delay_ms(2);
    IOCLR0 = E;

    IOCLR0 = LCD_D;
    IOSET0 = (data & 0x0F) << 14;
    IOSET0 = E;
    delay_ms(2);
    IOCLR0 = E;
}

void LCD_STR(unsigned char *s)
{
    while (*s)
        LCD_DATA(*s++);
}

void LCD_SCROLL_TITLE(unsigned char *s)
{
    unsigned int i;
    int len = 0;
    int pos;
    int index;

    while (s[len])
        len++;

    for (pos = -15; pos < len + 15; pos++)
    {
        LCD_COMMAND(0x80);

        for (i = 0; i < 16; i++)
        {
            index = pos + i;

            if (index >= 0 && index < len)
                LCD_DATA(s[index]);
            else
                LCD_DATA(' ');
        }

        delay_ms(50);
    }

    LCD_COMMAND(0x01);
}





