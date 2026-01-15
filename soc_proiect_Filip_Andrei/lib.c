#include <stdint.h>

__root int16_t modulo(int16_t lhs, int16_t rhs)
{
  return lhs % rhs;
}

/**
@brief Verifica daca primul argument este multiplul celui de al doilea
@param num Termenul de verificat
@param div Termenul de verificat daca este divizorul termenului num
@returns 1 daca div este divizorul lui num, altfe 0
@return -1 daca div egal 0
*/
__root int16_t dividedBy(int16_t num, int16_t div) 
{
    if (div == 0) 
    {
        return -1;
    }

    if ((num % div) == 0) 
    {   
        return 1;
    }
    return 0;
}
