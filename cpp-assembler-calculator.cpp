#include <iostream>
#include <chrono>
#include <string>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <iomanip>

using namespace std;
using namespace chrono;

/**
 * Utility class for array operations
 * Handles input, generation, and output of arrays
 */
class ArrayUtils
{
public:
    /**
     * Input array elements from user
     * @param arr Array pointer
     * @param length Array length
     * @param prompt Message to display
     */
    void inputArray(int* arr, int length, const string& prompt)
    {
        cout << prompt << "\n";
        for (int i = 0; i < length; i++)
        {
            cin >> arr[i];
        }
    }

    /**
     * Generate random array within specified range
     * @param min Minimum value
     * @param max Maximum value
     * @param arr Array pointer
     * @param length Array length
     */
    void generateArray(int min, int max, int* arr, int length)
    {
        for (int i = 0; i < length; i++)
        {
            arr[i] = min + rand() % (max - min + 1);
        }
    }

    /**
     * Display single array
     * @param arr Array pointer
     * @param length Array length
     * @param prompt Message to display
     */
    void displayArray(int* arr, int length, const string& prompt)
    {
        cout << prompt;
        for (int i = 0; i < length; i++)
        {
            cout << arr[i] << ' ';
        }
        cout << endl;
    }

    /**
     * Display two arrays with quotient and remainder
     * @param quotient Array of quotients
     * @param remainder Array of remainders
     * @param length Array length
     * @param prompt Message to display
     */
    void displayArray(int* quotient, int* remainder, int length, const string& prompt)
    {
        cout << prompt;
        for (int i = 0; i < length; i++)
        {
            cout << "Quotient: " << quotient[i] << " ";
            cout << "Remainder: " << remainder[i] << "\n";
        }
    }
};

/**
 * Assembly-optimized arithmetic operations on arrays
 * Uses inline assembly for performance comparison
 */
class ArrayCalculatorAssembly
{
public:
    /**
     * Perform arithmetic operation on two arrays using assembly
     * @param a First array
     * @param b Second array
     * @param operation Arithmetic operator (+, -, *, /)
     * @param result Result array
     * @param length Array length
     * @return Status code (0 for success)
     */
    int calculateArrays(int* a, int* b, char operation, int* result, int length)
    {
        int* remainder = new int[length];

        // Copy pointers to local variables for assembly access
        int* localA = a;
        int* localB = b;
        int* localResult = result;
        int* localRemainder = remainder;
        int localLength = length;
        char localOp = operation;

        __asm {
            push esi
            push edi
            push ebx
            push ecx
            push edx

            mov esi, 0              /* ESI = index i */
            mov ecx, localLength    /* ECX = array length */

            cmp ecx, 0
            jle end_loop_all

            loop_start :
            /* Load array pointers */
            mov edi, localA
                mov ebx, localB

                /* Load a[i] and b[i] */
                mov eax, [edi + esi * 4]  /* EAX = a[i] */
                mov edx, [ebx + esi * 4]  /* EDX = b[i] */

                /* Check operation */
                mov bl, localOp

                cmp bl, '+'
                je addition

                cmp bl, '-'
                je subtraction

                cmp bl, '*'
                je multiplication

                cmp bl, '/'
                je division

                jmp default_case

                addition :
            add eax, edx
                xor edx, edx
                jmp store_result

                subtraction :
            sub eax, edx
                xor edx, edx
                jmp store_result

                multiplication :
            imul eax, edx
                xor edx, edx
                jmp store_result

                division :
            cmp edx, 0          /* Check for division by zero */
                je division_by_zero
                mov ebx, edx
                mov eax, [edi + esi * 4]
                cdq
                idiv ebx
                jmp store_result

                default_case :
            xor eax, eax        /* Result = 0 */
                xor edx, edx        /* Remainder = 0 */
                jmp store_result

                division_by_zero :
            mov eax, -1
                mov edx, -1
                jmp store_result

                store_result :
            /* Store result */
            mov edi, localResult
                mov[edi + esi * 4], eax

                /* Store remainder */
                mov edi, localRemainder
                mov[edi + esi * 4], edx

                /* Next iteration */
                inc esi
                cmp esi, ecx
                jl loop_start

                end_loop_all :
            pop edx
                pop ecx
                pop ebx
                pop edi
                pop esi
        }

        // Display results
        for (int i = 0; i < length; i++) {
            cout << a[i] << operation << b[i] << " = ";
            cout << "Quotient: " << result[i] << " ";
            cout << "Remainder: " << remainder[i] << "\n";
        }

        delete[] remainder;
        return 0;
    }
};

/**
 * Standard C++ implementation of array arithmetic operations
 * Used for performance comparison with assembly version
 */
class ArrayCalculatorCpp
{
public:
    /**
     * Perform arithmetic operation on two arrays using C++
     * @param a First array
     * @param b Second array
     * @param operation Arithmetic operator (+, -, *, /)
     * @param result Result array
     * @param length Array length
     * @return Status code (0 for success)
     */
    int calculateArrays(int* a, int* b, char operation, int* result, int length)
    {
        int* remainder = new int[length]();

        for (int i = 0; i < length; i++)
        {
            int x = a[i];
            int y = b[i];
            int z = result[i];

            if (operation == '+')
            {
                z = x + y;
                remainder[i] = 0;  // No remainder for addition
            }
            else if (operation == '-')
            {
                z = x - y;
                remainder[i] = 0;  // No remainder for subtraction
            }
            else if (operation == '*')
            {
                z = x * y;
                remainder[i] = 0;  // No remainder for multiplication
            }
            else if (operation == '/')
            {
                if (y == 0)
                {
                    z = 0;
                    remainder[i] = 0;
                }
                else
                {
                    z = x / y;
                    remainder[i] = x % y;
                }
            }
            else
            {
                z = 0;
                remainder[i] = 0;
            }

            result[i] = z;
            cout << a[i] << operation << b[i] << " = ";
            cout << "Quotient: " << result[i] << " ";
            cout << "Remainder: " << remainder[i] << "\n";
        }

        delete[] remainder;
        return 0;
    }
};

/**
 * Assembly-optimized exponentiation
 * Implements fast exponentiation algorithm using inline assembly
 */
class ExponentiationAssembly
{
public:
    /**
     * Calculate power using assembly optimization
     * @param base Base number
     * @param exponent Exponent
     * @param result Reference to store result
     */
    void calculatePower(int base, int exponent, int& result)
    {
        int localBase = base;
        int localExponent = exponent;
        int localResult = 0;

        __asm {
            mov eax, localBase
            mov ecx, localExponent
            mov ebx, eax

            cmp ecx, 0
            je zero_power   /* Power = 0 */

            cmp ecx, 1
            je one_power    /* Power = 1 */

            /* Check parity */
            mov edx, ecx
            and edx, 1      /* Check least significant bit */
            jnz odd_power   /* If non-zero, exponent is odd */

            /* EVEN exponent */
            mov eax, 1      /* result = 1 */
            even_loop:
            test ecx, ecx
                jz even_done    /* exponent = 0, exit */

                /* Check least significant bit */
                mov edx, ecx
                and edx, 1
                jz even_skip    /* if even, skip multiplication */

                /* Multiply result by current base */
                imul eax, ebx

                even_skip :
            /* Square the base */
            imul ebx, ebx

                /* Divide exponent by 2 */
                shr ecx, 1
                jmp even_loop

                even_done :
            mov localResult, eax
                jmp done

                /* ODD exponent */
                odd_power :
            mov eax, 1      /* result = 1 */
                odd_loop :
                test ecx, ecx
                jz odd_done     /* exponent = 0, exit */

                /* Check least significant bit */
                mov edx, ecx
                and edx, 1
                jz odd_skip     /* if even, skip multiplication */

                /* Multiply result by current base */
                imul eax, ebx

                odd_skip :
            /* Square the base */
            imul ebx, ebx

                /* Divide exponent by 2 */
                shr ecx, 1
                jmp odd_loop

                odd_done :
            mov localResult, eax
                jmp done

                zero_power :
            mov localResult, 1
                jmp done

                one_power :
            mov eax, localBase
                mov localResult, eax

                done :
        }

        result = localResult;
        cout << base << "^" << exponent << " = " << result << endl;
    }
};

/**
 * Standard C++ implementation of exponentiation
 * Used for performance comparison with assembly version
 */
class ExponentiationCpp
{
public:
    /**
     * Calculate power using standard C++ pow function
     * @param base Base number
     * @param exponent Exponent
     * @param result Reference to store result
     */
    void calculatePower(int base, int exponent, int& result)
    {
        result = pow(base, exponent);
        cout << base << "^" << exponent << " = " << result << endl;
    }
};

/**
 * Main application
 * Demonstrates and compares performance of assembly vs C++ implementations
 */
int main()
{
    srand(static_cast<unsigned int>(time(nullptr)));

    // Initialize utility classes
    ArrayUtils arrayUtils;
    ArrayCalculatorAssembly calculatorAssembly;
    ArrayCalculatorCpp calculatorCpp;
    ExponentiationAssembly exponentAssembly;
    ExponentiationCpp exponentCpp;

    int arrayLength = 0;
    char operation;
    const int MIN_VALUE = -1000;
    const int MAX_VALUE = 1000;
    int num1 = 0, num2 = 0, result = 0;

    // Get array configuration
    cout << "Enter array length: ";
    cin >> arrayLength;

    // Allocate arrays
    int* array1 = new int[arrayLength];
    int* array2 = new int[arrayLength];
    int* resultArray = new int[arrayLength];

    // Generate random arrays
    arrayUtils.generateArray(MIN_VALUE, MAX_VALUE, array1, arrayLength);
    arrayUtils.generateArray(MIN_VALUE, MAX_VALUE, array2, arrayLength);

    // Display generated arrays
    arrayUtils.displayArray(array1, arrayLength, "First array: ");
    cout << "\n" << endl;
    arrayUtils.displayArray(array2, arrayLength, "Second array: ");

    // Get operation
    cout << "\nEnter operation (+, -, *, /): ";
    cin >> operation;

    // Benchmark assembly implementation
    auto startAssembly = high_resolution_clock::now();
    calculatorAssembly.calculateArrays(array1, array2, operation, resultArray, arrayLength);
    auto endAssembly = high_resolution_clock::now();
    auto durationAssembly = duration_cast<milliseconds>(endAssembly - startAssembly);

    // Benchmark C++ implementation
    auto startCpp = high_resolution_clock::now();
    calculatorCpp.calculateArrays(array1, array2, operation, resultArray, arrayLength);
    auto endCpp = high_resolution_clock::now();
    auto durationCpp = duration_cast<milliseconds>(endCpp - startCpp);

    // Display performance results
    cout << "\nAssembly implementation execution time: "
        << durationAssembly.count() << " ms\n";
    cout << "C++ implementation execution time: "
        << durationCpp.count() << " ms\n\n";

    // Get exponentiation values
    cout << "Enter base number: ";
    cin >> num1;
    cout << "Enter exponent: ";
    cin >> num2;

    // Benchmark assembly exponentiation
    auto startExpAssembly = high_resolution_clock::now();
    exponentAssembly.calculatePower(num1, num2, result);
    auto endExpAssembly = high_resolution_clock::now();
    auto durationExpAssembly = duration_cast<milliseconds>(endExpAssembly - startExpAssembly);

    // Benchmark C++ exponentiation
    auto startExpCpp = high_resolution_clock::now();
    exponentCpp.calculatePower(num1, num2, result);
    auto endExpCpp = high_resolution_clock::now();
    auto durationExpCpp = duration_cast<milliseconds>(endExpCpp - startExpCpp);

    // Display exponentiation performance results
    cout << "\nAssembly exponentiation execution time: "
        << durationExpAssembly.count() << " ms\n";
    cout << "C++ exponentiation execution time: "
        << durationExpCpp.count() << " ms\n";

    // Clean up
    delete[] array1;
    delete[] array2;
    delete[] resultArray;

    return 0;
}