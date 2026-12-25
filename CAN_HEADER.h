#include <LPC21xx.H>

typedef struct
{
    unsigned int id;
    unsigned int dlc;
    unsigned int rtr;
    unsigned int byteA;
    unsigned int byteB;
} CAN_MSG;

void CAN_init(void);
void CAN_tx(CAN_MSG m1);
void CAN_rx(CAN_MSG *m1);

void CAN_init(void)
{
    PINSEL1 |= 0x00014000;      // P0.23 RD2, P0.24 TD2

    VPBDIV = 1;

    C2MOD = 0x1;                // reset mode
    AFMR  = 0x2;                // accept all
    C2BTR = 0x001C001D;         // 125 kbps @ 60 MHz
    C2MOD = 0x0;                // normal mode
}

void CAN_tx(CAN_MSG m1)
{
    

    C2TID1 = m1.id;
    C2TFI1 = (m1.dlc << 16);

    if (m1.rtr == 0)
    {
        C2TFI1 &= ~(1 << 30);
        C2TDA1 = m1.byteA;
        C2TDB1 = m1.byteB;
    }
    else
    {
        C2TFI1 |= (1 << 30);
    }

    C2CMR = (1 << 0) | (1 << 5);    // TX request, buffer 1

    /* CHANGED: don't hang forever if nobody ACKs */
    while ((C2GSR & (1 << 3)) == 0);
    
        /*if (++timeout > 300000)
        {
            C2CMR = (1 << 1);       // abort transmission
            break;
        }
    */
	                             
}

void CAN_rx(CAN_MSG *m1)
{
    while ((C2GSR & 0x01) == 0);

    m1->id  = C2RID;
    m1->dlc = (C2RFS >> 16) & 0xF;
    m1->rtr = (C2RFS >> 30) & 0x1;

    if (m1->rtr == 0)
    {
        m1->byteA = C2RDA;
        m1->byteB = C2RDB;
    }

    C2CMR = (1 << 2);               // release RX buffer
}

