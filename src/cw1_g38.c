/* AHIMBISIBWE MOSES
 * ICT 1202 / 1203 Coursework One - Group 38
 * Case 38, Version G: Mobile Money Charges (Merchant Payment)
 *
 * Fee depends on the amount band. On a promotion day the customer
 * also gets cashback. All money is in whole shillings (int).
 */
#include <stdio.h>
#include <time.h>

/* Program heading */
#define PROGRAM_NAME     "MERCHANT PAYMENT CALCULATOR"
#define CLIENT_NAME      "Mobile Money Agent"
#define GROUP_NUMBER     38

/* Valid payment amounts (UGX) */
#define MIN_PAYMENT      500
#define MAX_PAYMENT      5000000

/* Lowest amount in each band that has a fee (UGX) */
#define LOW_BAND_START   10000
#define MID_BAND_START   100000
#define TOP_BAND_START   1000000

/* Fee for each band (UGX) */
#define NO_FEE           0
#define LOW_BAND_FEE     500
#define MID_BAND_FEE     1500
#define TOP_BAND_FEE     3000

/* Promotion */
#define CASHBACK_PERCENT 1
#define PROMO_YES        1
#define PROMO_NO         0

int main(void)
{
    int amount;          /* payment typed by the user        */
    int promo;           /* 1 = promotion day, 0 = not       */
    int fee;
    int totalPaid;
    int cashback;
    int netCost;         /* total paid minus cashback        */
    char after;          /* character typed after the number */
    time_t now;
    char dateText[30];

    printf("========================================\n");
    printf("  %s\n", PROGRAM_NAME);
    printf("  %s\n", CLIENT_NAME);
    printf("  Group %d\n", GROUP_NUMBER);
    printf("========================================\n\n");

    /* Input 1: payment amount. It must be a whole number in range.
       Enter must come straight after the number, so letters and
       decimals are rejected. %9d stops very long numbers overflowing. */
    printf("Enter payment amount (UGX 500 to 5,000,000): ");
    if (scanf("%9d%c", &amount, &after) != 2 || after != '\n'
        || amount < MIN_PAYMENT || amount > MAX_PAYMENT)
    {
        printf("\nRejected: Payment amount must be a whole number "
               "from 500 to 5,000,000 UGX. No slip is printed.\n");
        return 1;
    }

    /* Input 2: promotion day. Only 1 or 0 is accepted. */
    printf("Is it a promotion day? (1 = yes, 0 = no): ");
    if (scanf("%9d%c", &promo, &after) != 2 || after != '\n'
        || (promo != PROMO_YES && promo != PROMO_NO))
    {
        printf("\nRejected: Promotion day must be 1 or 0. "
               "No slip is printed.\n");
        return 1;
    }

    /* Choose the fee. Checked from the lowest band upwards. */
    if (amount < LOW_BAND_START)
    {
        fee = NO_FEE;
    }
    else if (amount < MID_BAND_START)
    {
        fee = LOW_BAND_FEE;
    }
    else if (amount < TOP_BAND_START)
    {
        fee = MID_BAND_FEE;
    }
    else
    {
        fee = TOP_BAND_FEE;
    }

    /* Cashback is only given on a promotion day.
       Any part of a shilling is dropped. */
    if (promo == PROMO_YES)
    {
        cashback = amount * CASHBACK_PERCENT / 100;
    }
    else
    {
        cashback = 0;
    }

    totalPaid = amount + fee;
    netCost = totalPaid - cashback;
    
    /* Own extensions: date and time, and a receipt number */
    now = time(NULL);
    strftime(dateText, sizeof(dateText), "%d/%m/%Y %H:%M:%S", localtime(&now));

    printf("\n========================================\n");
    printf("         MERCHANT PAYMENT SLIP\n");
    printf("========================================\n");
    printf("%-18s MP%d-%ld\n", "Receipt No:", GROUP_NUMBER, (long)now);
    printf("%-18s %s\n", "Date:", dateText);
    printf("----------------------------------------\n");
    printf("%-18s UGX %10d\n", "Payment amount:", amount);
    printf("%-18s UGX %10d\n", "Fee:", fee);
    printf("%-18s UGX %10d\n", "Total paid:", totalPaid);
    printf("----------------------------------------\n");
    printf("%-18s UGX %10d\n", "Cashback:", cashback);
    printf("%-18s UGX %10d\n", "Net cost to you:", netCost);
    printf("========================================\n");
    printf("      Thank you for your payment.\n");

    return 0;
}


