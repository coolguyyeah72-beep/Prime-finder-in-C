#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <math.h>
#include <time.h>
#include <inttypes.h>



long long indexToValue(long long checkIndex) {
	return (checkIndex * 2) + 3;
}
long long valueToIndex(long long indexValue) {
	return (indexValue - 3) / 2;
}


char* boolList1bit(long long maxNum) {
	//input/2 -2 has to be divisble by 8 
	//outputs a char array of size maxnum/2/8 bytes
	maxNum = (long long)ceil(((maxNum) / (double)8.0));
	char* betterBool;
	printf("this aught to take up %lld megabytes of ram\n", maxNum/1000000);
	betterBool = (char*)calloc(maxNum, sizeof(char));
	return betterBool;//name is technically a misnomer
}

int getBoolForIndex(char* pointer, long long spotLook) {
	/* first take spotlook a nd get floor div by 8 and the remainder
	next look in the div spot in the pointer
	then look in the bit spot using bitmask
	return true or false*/
	int banana[8] = { 1,2,4,8,16,32,64,128 };
	long long bytePos = (spotLook / 8);
	int subByte = (spotLook % 8);
	int byteMask = banana[subByte];
	char bytevalue = pointer[bytePos];
	if (byteMask & bytevalue) {
		return 1;
	}
	return 0;

}


void setBoolForIndex(char* extrapointer, long long position) {//this will take a position in the list and make it a certain value
	
	int banana[8] = {1,2,4,8,16,32,64,128};
	long long bytePos = (position / 8);
	int subByte = (position % 8);
	int byteMask = banana[subByte];
	//printf("byte number %lld and bit number %d\n",bytePos,subByte);
	char bytevalue = extrapointer[bytePos];
	extrapointer[bytePos] = extrapointer[bytePos] | byteMask;


}


int main()
{
	long long startvalue;
	long long realvalue;
	long long subindex;
	long long index;
	printf("1 = yes, 0 = no\n");
	printf("gimme number \n");
	scanf_s("%lld", &startvalue);
	long long temporary = (long long)ceil(((startvalue) / (double)8.0));
	printf("this aught to take up %lld megabytes of ram\n", temporary / 1000000);
	int letSaGo;
	printf("type a one if your computer cant handle that. if it can then type 0\n");
	scanf_s("%d", &letSaGo);
	
	if (letSaGo) {
		return 0;
	}


	if (startvalue % 2 == 1) {
		startvalue += 1;
	}
	long long maximumIndex = (startvalue - 2) / 2;
	printf_s("\ndo you want to save the output to a txt file? 1/0\n");
	int toSave;
	long long a = 1;
	scanf_s("%d", &toSave);
	time_t startTime;
	time_t endTime;
	time(&startTime);

	char* primeBools;
	//bool primeBools[startvalue-1];
	//printf_s("reserving ram should be taking up %lld  Megabytes of ram", ((startvalue - 1) * sizeof(bool) / 1000000 / 2));
	primeBools = boolList1bit((startvalue / 2) - 2);
	if (primeBools == NULL) {
		exit(538);
	}
	/*for (int setter = 0; setter < startvalue-1; setter++) {
		primeBools[setter]=true;

	}
	*/
	long long maxCheck = (long long)sqrt(startvalue);
	printf("\nbegining the sieve\n");
	for (index = 0; index < maximumIndex; index++) {
		realvalue = indexToValue(index);

		if (realvalue > maxCheck) {
			break;
		}
		if (getBoolForIndex(primeBools, index)) { //true=composite
			continue;
		}
		printf("\r%.2f Percent done   ", (realvalue/(double)maxCheck)*100);
		for (subindex = valueToIndex(realvalue); subindex < maximumIndex; subindex = subindex + realvalue) {
			if (indexToValue(subindex) > realvalue) {
				setBoolForIndex(primeBools, subindex);
			}
		}
	}
	printf("\nsieve done waiting in results.");

	if (toSave) {
		char filename[50];
		snprintf(filename, sizeof(filename), "primes to %lld.primebin", startvalue);
		FILE* fptr;
		fptr = fopen(filename, "wb");
		long long getter = 2;
		long long poopy = sizeof(*primeBools) / sizeof(primeBools[0]);
		printf("\n%lld\n", poopy);
		fwrite(primeBools, sizeof(char), ceil(((startvalue - 2) / 2)/(double)8.0), fptr);
		fwrite(&startvalue, sizeof(long long), 1, fptr);
		fclose(fptr);
		for (long long getter = 0; getter < maximumIndex; getter++) {
			if (!(getBoolForIndex(primeBools, getter))) {
				a++;
				//printf("%d,",getter+2);
			}
		}
	}
	else {
		for (long long getter = 0; getter < maximumIndex; getter++) {
			if (!(getBoolForIndex(primeBools, getter))) {
				a++;
				//printf("%d,",getter+2);
			}
		}
	}

	printf_s("\n%lld primes to %lld", a, startvalue);
	free(primeBools);
	time(&endTime);
	printf_s("\n%lld seconds", endTime - startTime);

	primeBools = NULL;
	system("pause");
	return 0;

}