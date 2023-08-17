#include "stdio.h"
#include "stdint.h"
struct _j
{
    uint8_t a;
    void (*f)(uint8_t a);
};
struct _j j_t[2];
void plus(uint8_t a)
{
    printf("%d",a+1);
}
void time(uint8_t a)
{
    printf("%d",a*a);
}
void j_t_init(void)
{
    j_t[0].a=5;
    j_t[0].f=plus;
    j_t[1].a=6;
    j_t[1].f=time;

}
int main(void)
{
    j_t_init();
    for (uint8_t i = 0; i < 2; i++)
    {
        if(j_t[i].f==NULL)return;
        j_t[i].f(j_t[i].a);
    }
return;    

    }

