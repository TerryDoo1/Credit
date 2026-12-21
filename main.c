#include <cs50.h>
#include <stdio.h>
long truncate(long);
int get_remainder(long);
int sum_digits(long);


int main(void)
//reads card number and returns the card
// brand or invalid if the number cannot exist
{
    int sum_1 = 0;
    int sum_2 = 0;
    int mod = 0;

    long number = get_long("input your credit card number ");
    //copys the long so there exists a non truncated version for company checking later
    long company_check = number;
    while (number != 0)
    {
        mod ++;
        //sums every other digit starting at the end
        if (mod % 2 == 1)
        {
            sum_2 += get_remainder(number);
        }
        //doubles every other digit starting at the second from the
        //end and sums the digits
        else
        {
            sum_1 += sum_digits((2 * get_remainder(number)));
        }
        number = truncate(number);
    }

    //checks by Luhn's algorithm whether when the two sums
    // are summed its remainder when divided by 10 is 0

    if ((sum_1 + sum_2) % 10 != 0)
    {
        printf("INVALID\n");
    }

    while (company_check >= 100)
    {
        company_check = truncate(company_check);
    }
    if (company_check == 34 || company_check == 37)
    {
        printf("AMEX\n");
    }
    else if (company_check == 51 || company_check == 52 || company_check == 53 || company_check == 54 || company_check == 55)
    {
        printf("MASTERCARD\n");
    }
    else if (truncate(company_check) == 40)
    {
        printf("VISA\n");
    }
}

long truncate(long number)
//the ones place value of a number is subtracted from
// the original value and is divided by 10 so the process can be repeated
{
    number = (number - (number % 10)) / 10;
    return number;
}

int get_remainder(long number)
//returns the ones place value of a number
{
    number = (number % 10);
    return number;
}

int sum_digits(long number)
//sums the indiviudal digits of a number and returns this value
{
    int x = 0;
    while (number != 0)
    {
        x += get_remainder(number);
        number = truncate(number);
    }
    return x;
}
