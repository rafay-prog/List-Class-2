#include <iostream>
using namespace std;
void bubbleSort(int*arr1, int size);
class List
{
protected:
	int*arr;
	int maxSize;
	int currentSize;
public:
	List(int*arr, int currentSize) :currentSize(currentSize)
	{
		this->arr = new int[currentSize];
		for (int i = 0; i < currentSize; i++)
		{
			this->arr[i] = arr[i];
		}
	}
	~List()
	{
		if (arr)
		{
			delete[]arr;
		}
		arr = NULL;
	}
	virtual int* arrayIntersection(int*arr2, int size2) = 0
	{
		int intersectionSize = 0;
		int*intersectionArray = new int[intersectionSize];
		bubbleSort(arr, currentSize);
		for (int i = 0; i < currentSize; i++)
		{
			for (int j = 0; j < size2; j++)
			{
				if (arr[i] == arr2[j] && arr[i] != arr[i + 1])
				{
					intersectionSize++;
					intersectionArray[intersectionSize - 1] = arr[i];
					break;
				}
			}
		}
		intersectionSize++;
		intersectionArray[intersectionSize - 1] = -1;
		return intersectionArray;
	}

	virtual void findSubArr(int*arr2, int size2) = 0
	{
		int k = 0, count = 0;
		for (int i = 0; i < currentSize; i++)
		{
			if (arr[i] == arr2[k])
			{
				count++;
				k++;
				if (count == size2)
				{
					break;
				}
			}
			else if (arr[i] != arr2[k])
			{
				count = 0;
				k = 0;
			}
		}
		if (count == size2)
		{
			cout << "Sub Array is Present." << "\n";
		}
		else
		{
			cout << "Sub Array is not Present." << "\n";
		}
	}
	

	virtual void findPrime() = 0;
	virtual int* distinctPrime() = 0;
};

class myList :public List
{

public:
	myList(int*arr, int size) :List(arr, size){}

	int* arrayIntersection(int*arr2, int size2)
	{
		int intersectionSize = 0;
		int*intersectionArray = new int[intersectionSize];
		bubbleSort(arr, currentSize);
		for (int i = 0; i < currentSize; i++)
		{
			for (int j = 0; j < currentSize; j++)
			{
				if (arr[i] == arr2[j] && arr[i] != arr[i + 1])
				{
					intersectionSize++;
					intersectionArray[intersectionSize - 1] = arr[i];
					break;
				}
			}
		}
		intersectionSize++;
		intersectionArray[intersectionSize - 1] = -1;
		return intersectionArray;
	}

	void findSubArr(int*arr2, int size2)
	{
		int k = 0, count = 0;
		for (int i = 0; i < currentSize; i++)
		{
			if (arr[i] == arr2[k])
			{
				count++;
				k++;
				if (count == size2)
				{
					break;
				}
			}
			else if (arr[i] != arr2[k])
			{
				count = 0;
				k = 0;
			}
		}
		if (count == size2)
		{
			cout << "Sub Array is Present." << "\n";
		}
		else
		{
			cout << "Sub Array is not Present." << "\n";
		}
	}

	void findPrime()
	{
		int primeSize = 0;
		int* primeArray = new int[primeSize];
		int primeCount = 0;
		for (int i = 0; i < currentSize; i++)
		{
			for (int j = 1; j <= arr[i]; j++)
			{
				if (arr[i] % j == 0)
				{
					primeCount++;
				}
			}
			if (primeCount == 2)
			{
				primeSize++;
				primeArray[primeSize - 1] = arr[i];
			}
			primeCount = 0;
		}


		if (primeSize > 0)
		{
			cout << "Prime Number are:" << "\n";
			for (int i = 0; i < primeSize; i++)
			{
				cout << primeArray[i] << " ";
			}
			cout << "\n";
			cout << "Total Count of Prime Numbers = " << primeSize << "\n";
		}
		else
		{
			cout << "No prime Numbers exist." << "\n";
		}
	}

	int* distinctPrime()
	{
		int primeSize = 0;
		int* primeArray = new int[primeSize];
		int primeCount = 0;
		for (int i = 0; i < currentSize; i++)
		{
			for (int j = 1; j <= arr[i]; j++)
			{
				if (arr[i] % j == 0)
				{
					primeCount++;
				}
			}
			if (primeCount == 2)
			{
				primeSize++;
				primeArray[primeSize - 1] = arr[i];
			}
			primeCount = 0;
		}

		bubbleSort(primeArray, primeSize);

		int newSize = 0;
		int*newArray = new int[newSize];
		for (int i = 0; i < primeSize; i++)
		{
			for (int j = 0; j < primeSize; j++)
			{
				if (primeArray[i] == primeArray[j] && primeArray[i] != primeArray[i + 1])
				{
					newSize++;
					newArray[newSize - 1] = primeArray[i];
					break;
				}
			}
		}
		newSize++;
		newArray[newSize - 1] = -1;
		return newArray;
	}


};

void bubbleSort(int*arr1, int size)
{
	for (int i = 0; i < size - 1; i++)
	{
		for (int j = 0; j < size - 1; j++)
		{
			if (arr1[j] > arr1[j + 1])
			{
				int temp = arr1[j];
				arr1[j] = arr1[j + 1];
				arr1[j + 1] = temp;
			}
		}
	}
}
int main()
{
	int size1 = 5;
	int*arr1 = new int[size1];
	arr1[0] = 2;
	arr1[1] = 5;
	arr1[2] = 3;
	arr1[3] = 11;
	arr1[4] = 2;




	/*cout << "Enter Input for Array:" << "\n";
	for (int i = 0; i < size1; i++)
	{
		cout << "Element No " << i + 1<<" :";
		cin >> arr1[i];
	}*/

	/*int size2 = 5;
	int*arr2 = new int[size2];

	cout << "Enter Input for Array:" << "\n";
	for (int i = 0; i < size2; i++)
	{
		cout << "Element No " << i + 1 << " :";
		cin >> arr2[i];
	}*/

	List*L1 = new myList(arr1,size1);

	/*L1->findPrime();*/

	int*distinctArray;
	distinctArray=L1->distinctPrime();

	cout << "Array of Distinct Prime Is:" << "\n";
	for (int i = 0; distinctArray[i] != -1; i++)
	{
		cout << distinctArray[i] << " ";
	}
	cout << "\n"; 

	/*L1->findSubArr(arr2,size2);*/

	/*int*intersectionArray;
	intersectionArray=L1->arrayIntersection(arr2, size2);

	cout << "Intersection of Array Is:" << "\n";
	for (int i = 0; intersectionArray[i] != -1; i++)
	{
		cout << intersectionArray[i] << " ";
	}
	cout << "\n";*/


	system("pause");
	return 0;
}