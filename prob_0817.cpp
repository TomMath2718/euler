#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

void p0817_test_val(unsigned __int64 test_val, unsigned __int64 *mval, unsigned __int64 pv)
{
	unsigned __int64 sqr, div, mod;
	unsigned __int64 tlo, thi, mod2, div2, idx;

	// This is what we are trying to do:
	// 	
	//sqr = test_val * test_val;
	//mod = sqr % pv;
	//div = sqr / pv;
	//div = div % pv;

	// test_val can be larger than 2^32, so modulo / divide it first before we square it
	// test_val = thi * pv + tlo, so test_val^2 = thi^2*pv^2 + 2*thi*tlo*pv + tlo^2
	tlo = test_val % pv;
	thi = test_val / pv;
	mod2 = (tlo * tlo) % pv;
	div2 = (tlo * tlo) / pv;
	div2 += 2 * tlo * thi;
	div2 %= pv;

	if (mod2 >= (pv - 100000))
	{
		idx = pv - mod2 - 1;
		if (mval[idx] == 0) mval[idx] = test_val;
	}
	if (div2 >= (pv - 100000))
	{
		idx = pv - div2 - 1;
		if (mval[idx] == 0) mval[idx] = test_val;
	}
}

void prob_0817(void)
{
	unsigned __int64 mval[100000], test_val, i, k, pv, base, sum;
	double based;
	unsigned cnt;
	pv = 1000000007;

	memset(mval, 0, sizeof(mval));
	for (i = 1; i <= pv / 2; i++)	// 
	{
		// Aim for sqrt(n * pv), rounded down. This is likely to yield something!
		test_val = (unsigned __int64)sqrt(i * pv);
		p0817_test_val(test_val, mval, pv);
	}
	for (k = 1; k < 200; k++)
	{
		// Try again with pv * sqrt(2)
		based = (double)pv * sqrt((double)k);
		base = (unsigned __int64)based + 1;
		for (i = base - 52000; i <= base - 1; i++)
		{
			// Aim for sqrt(n * pv), rounded down. This is likely to yield something!
			test_val = i;
			p0817_test_val(test_val, mval, pv);
		}
	}

	cnt = 0;
	sum = 0;
	for (i = 0; i < 100000; i++)
	{
		if (mval[i] != 0) cnt++;
		sum += mval[i];
	}
	cnt = cnt;
}
