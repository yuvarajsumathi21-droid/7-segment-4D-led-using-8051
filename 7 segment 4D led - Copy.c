#include <REGX51.H>

unsigned char seg[] =
{
    0x3F, //0
    0x06, //1
    0x5B, //2
    0x4F, //3
    0x66, //4
    0x6D, //5
    0x7D, //6
    0x07, //7
    0x7F, //8
    0x6F  //9
};
void delay()
{
    unsigned int i,j;

    for(i=0;i<100;i++);
   
}

void display(unsigned int value)
{
    unsigned int one, ten, hun, thou;
    one  = value % 10;
    ten  = (value / 10) % 10;
    hun  = (value / 100) % 10;
    thou = (value / 1000) % 10;

    /* D1 — Leftmost ? thousands */
    P3 = 0xFE;          // P3.0 ? leftmost digit
    P2 = seg[one];
    delay();

    /* D2 ? hundreds */
    P3 = 0xFD;
    P2 = seg[ten];
    delay();

    /* D3 ? tens */
    P3 = 0xFB;
    P2 = seg[hun];
    delay();

    /* D4 — Rightmost ? units */
    P3 = 0xF7;          // P3.3 ? rightmost digit
    P2 = seg[thou];
    delay();
}

void main()
{
    unsigned int count = 0;
    unsigned int i;

    P2 = 0x00;
    P3 = 0x00;

    while(1)
    {
        for(i=0;i<50;i++)
        {
            display(count);
        }
        count++;
        if(count > 9999)
        {
            count = 0;
        }
    }
}