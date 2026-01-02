/* Downloaded from https://repo.progsbase.com - Code Developed Using progsbase. */

#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include <string.h>
#include <wchar.h>

#define strparam(str) (str), wcslen(str)

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

struct ByteArray;
typedef struct ByteArray ByteArray;

struct ByteArrayReference;
typedef struct ByteArrayReference ByteArrayReference;

struct BooleanArrayReference;
typedef struct BooleanArrayReference BooleanArrayReference;

struct BooleanReference;
typedef struct BooleanReference BooleanReference;

struct CharacterReference;
typedef struct CharacterReference CharacterReference;

struct NumberArrayReference;
typedef struct NumberArrayReference NumberArrayReference;

struct NumberReference;
typedef struct NumberReference NumberReference;

struct StringArrayReference;
typedef struct StringArrayReference StringArrayReference;

struct StringReference;
typedef struct StringReference StringReference;

struct ByteArray{
  double *bytes;
  size_t bytesLength;
};

struct ByteArrayReference{
  ByteArray *bytes;
};

struct BooleanArrayReference{
  _Bool *booleanArray;
  size_t booleanArrayLength;
};

struct BooleanReference{
  _Bool booleanValue;
};

struct CharacterReference{
  wchar_t characterValue;
};

struct NumberArrayReference{
  double *numberArray;
  size_t numberArrayLength;
};

struct NumberReference{
  double numberValue;
};

struct StringArrayReference{
  StringReference **stringArray;
  size_t stringArrayLength;
};

struct StringReference{
  wchar_t *string;
  size_t stringLength;
};

double *MakeCRC32Table(size_t *returnArrayLength);
double UpdateCRC32(double crc, ByteArray *buf, double *crc_table, size_t crc_tableLength);
double CalculateCRC32(ByteArray *buf);
double CRC32OfInterval(ByteArray *data, double from, double length);

double test();

double Negate(double x);
double Positive(double x);
double Factorial(double x);
double Round(double x);
double BankersRound(double x);
double Ceil(double x);
double Floor(double x);
double Truncate(double x);
double Absolute(double x);
double Logarithm(double x);
double NaturalLogarithm(double x);
double Sin(double x);
double Cos(double x);
double Tan(double x);
double Asin(double x);
double Acos(double x);
double Atan(double x);
double Atan2(double y, double x);
double Squareroot(double x);
double Exp(double x);
_Bool DivisibleBy(double a, double b);
double Combinations(double n, double k);
double Permutations(double n, double k);
_Bool EpsilonCompare(double a, double b, double epsilon);
double GreatestCommonDivisor(double a, double b);
double GCDWithSubtraction(double a, double b);
_Bool IsInteger(double a);
_Bool GreatestCommonDivisorWithCheck(double a, double b, NumberReference *gcdReference);
double LeastCommonMultiple(double a, double b);
double Sign(double a);
double Max(double a, double b);
double Min(double a, double b);
double Power(double a, double b);
double Gamma(double x);
double LogGamma(double x);
double LanczosApproximation(double z);
double Beta(double x, double y);
double Sinh(double x);
double Cosh(double x);
double Tanh(double x);
double Cot(double x);
double Sec(double x);
double Csc(double x);
double Coth(double x);
double Sech(double x);
double Csch(double x);
double Error(double x);
double ErrorInverse(double x);
double FallingFactorial(double x, double n);
double RisingFactorial(double x, double n);
double Hypergeometric(double a, double b, double c, double z, double maxIterations, double precision);
double HypergeometricDirect(double a, double b, double c, double z, double maxIterations, double precision);
double BernouilliNumber(double n);
double AkiyamaTanigawaAlgorithm(double n);

double And4Byte(double n1, double n2);
double And2Byte(double n1, double n2);
double AndByte(double n1, double n2);
double AndBytes(double n1, double n2, double bytes);
double Or4Byte(double n1, double n2);
double Or2Byte(double n1, double n2);
double OrByte(double n1, double n2);
double OrBytes(double n1, double n2, double bytes);
double Xor4Byte(double n1, double n2);
double Xor2Byte(double n1, double n2);
double XorByte(double n1, double n2);
double XorBytes(double n1, double n2, double bytes);
double Not4Byte(double b);
double Not2Byte(double b);
double NotByte(double b);
double NotBytes(double b, double length);
double ShiftLeft4Byte(double b, double amount);
double ShiftLeft2Byte(double b, double amount);
double ShiftLeftByte(double b, double amount);
double ShiftLeftBytes(double b, double amount, double length);
double ShiftRight4Byte(double b, double amount);
double ShiftRight2Byte(double b, double amount);
double ShiftRightByte(double b, double amount);
double ShiftRightBytes(double b, double amount, double length);
double RotateLeft4Byte(double w, double n);
double RotateRight4Bytes(double w, double n);

_Bool *CreateBooleanArrayFromNumber(size_t *returnArrayLength, double w, double size);
double BooleanArrayToNumber(_Bool *bits, size_t bitsLength);
_Bool *BooleanAnd(size_t *returnArrayLength, _Bool *a, size_t aLength, _Bool *b, size_t bLength);
_Bool *BooleanXor(size_t *returnArrayLength, _Bool *a, size_t aLength, _Bool *b, size_t bLength);
_Bool *BooleanNot(size_t *returnArrayLength, _Bool *a, size_t aLength);
_Bool *ShiftBitsRight4Byte(size_t *returnArrayLength, _Bool *w, size_t wLength, double n);

double ReadNextBit(double *data, size_t dataLength, NumberReference *nextbit);
double BitExtract(double b, double fromInc, double toInc);
double ReadBitRange(double *data, size_t dataLength, NumberReference *nextbit, double length);
void SkipToBoundary(NumberReference *nextbit);
double ReadNextByteBoundary(double *data, size_t dataLength, NumberReference *nextbit);
double Read2bytesByteBoundary(double *data, size_t dataLength, NumberReference *nextbit);

ByteArray *ReadXbytes(ByteArray *data, NumberReference *position, double length);
double Read4bytesBE(ByteArray *data, NumberReference *position);
double Read2bytesBE(ByteArray *data, NumberReference *position);
double ReadByte(ByteArray *data, NumberReference *position);
double Read4bytesLE(ByteArray *data, NumberReference *position);
void WriteByte(ByteArray *data, double b, NumberReference *position);
void Write2BytesLE(ByteArray *data, double b, NumberReference *position);
void Write4BytesLE(ByteArray *data, double b, NumberReference *position);
void Write2BytesBE(ByteArray *data, double b, NumberReference *position);
void Write4BytesBE(ByteArray *data, double b, NumberReference *position);
void WriteStringBytes(ByteArray *data, wchar_t *cs, size_t csLength, NumberReference *position);
double BytesRound(double x);
double *ByteArrayToNumberArray(size_t *returnArrayLength, ByteArray *src);
ByteArray *NumberArrayToByteArray(double *src, size_t srcLength);
_Bool ByteArraysEqual(ByteArray *a, ByteArray *b);
ByteArray *CopyByteArray(ByteArray *a);
double ByteArrayLength(ByteArray *response);
ByteArray *CreateAndFillByteArray(double length, double value);
ByteArray *CreateByteArray(double length);
void SetByte(ByteArray *array, double index, double value);
double GetByte(ByteArray *array, double index);
void AssertByteArraysEqual(ByteArray *a, ByteArray *b, NumberReference *failures);
void FreeByteArray(ByteArray *byteArray);
_Bool CopyByteArrayRange(ByteArray *a, double from, double to, ByteArray *b);

wchar_t *BytesToTextBase16(size_t *returnArrayLength, double *bytes, size_t bytesLength);
double *TextToBytesBase16(size_t *returnArrayLength, wchar_t *string, size_t stringLength);
void FreeBase64ByteCombinations(StringReference **comb, size_t combLength);
StringReference **GenerateBase16ByteCombinations(size_t *returnArrayLength);

BooleanReference *CreateBooleanReference(_Bool value);
BooleanArrayReference *CreateBooleanArrayReference(_Bool *value, size_t valueLength);
BooleanArrayReference *CreateBooleanArrayReferenceLengthValue(double length, _Bool value);
void FreeBooleanArrayReference(BooleanArrayReference *booleanArrayReference);
CharacterReference *CreateCharacterReference(wchar_t value);
NumberReference *CreateNumberReference(double value);
NumberArrayReference *CreateNumberArrayReference(double *value, size_t valueLength);
NumberArrayReference *CreateNumberArrayReferenceLengthValue(double length, double value);
void FreeNumberArrayReference(NumberArrayReference *numberArrayReference);
StringReference *CreateStringReference(wchar_t *value, size_t valueLength);
StringReference *CreateStringReferenceLengthValue(double length, wchar_t value);
void FreeStringReference(StringReference *stringReference);
StringArrayReference *CreateStringArrayReference(StringReference **strings, size_t stringsLength);
StringArrayReference *CreateStringArrayReferenceLengthValue(double length, wchar_t *value, size_t valueLength);
void FreeStringArrayReference(StringArrayReference *stringArrayReference);

double *StringToNumberArray(size_t *returnArrayLength, wchar_t *string, size_t stringLength);
wchar_t *NumberArrayToString(size_t *returnArrayLength, double *array, size_t arrayLength);
_Bool NumberArraysEqual(double *a, size_t aLength, double *b, size_t bLength);
_Bool BooleanArraysEqual(_Bool *a, size_t aLength, _Bool *b, size_t bLength);
_Bool StringsEqual(wchar_t *a, size_t aLength, wchar_t *b, size_t bLength);
void FillNumberArray(double *a, size_t aLength, double value);
void FillString(wchar_t *a, size_t aLength, wchar_t value);
void FillBooleanArray(_Bool *a, size_t aLength, _Bool value);
_Bool FillNumberArrayRange(double *a, size_t aLength, double value, double from, double to);
_Bool FillBooleanArrayRange(_Bool *a, size_t aLength, _Bool value, double from, double to);
_Bool FillStringRange(wchar_t *a, size_t aLength, wchar_t value, double from, double to);
double *CopyNumberArray(size_t *returnArrayLength, double *a, size_t aLength);
_Bool *CopyBooleanArray(size_t *returnArrayLength, _Bool *a, size_t aLength);
wchar_t *CopyString(size_t *returnArrayLength, wchar_t *a, size_t aLength);
_Bool CopyNumberArrayRange(double *a, size_t aLength, double from, double to, NumberArrayReference *copyReference);
_Bool CopyBooleanArrayRange(_Bool *a, size_t aLength, double from, double to, BooleanArrayReference *copyReference);
_Bool CopyStringRange(wchar_t *a, size_t aLength, double from, double to, StringReference *copyReference);
_Bool IsLastElement(double length, double index);
double *CreateNumberArray(size_t *returnArrayLength, double length, double value);
_Bool *CreateBooleanArray(size_t *returnArrayLength, double length, _Bool value);
wchar_t *CreateString(size_t *returnArrayLength, double length, wchar_t value);
void SwapElementsOfNumberArray(double *A, size_t ALength, double ai, double bi);
void SwapElementsOfStringArray(StringArrayReference *A, double ai, double bi);
void ReverseNumberArray(double *array, size_t arrayLength);

double *MakeCRC32Table(size_t *returnArrayLength){
  double c, n, k;
  double *crcTable;
  size_t crcTableLength;

  crcTable = (double*)calloc(sizeof(double) * (256.0), 1);
  crcTableLength = 256.0;

  for(n = 0.0; n < 256.0; n = n + 1.0){
    c = n;
    for(k = 0.0; k < 8.0; k = k + 1.0){
      if( !DivisibleBy(c, 2.0) ){
        c = Xor4Byte(3988292384.0, floor(c/2.0));
      }else{
        c = floor(c/2.0);
      }
    }
    crcTable[(int)(n)] = c;
  }

  *returnArrayLength = crcTableLength;
  return crcTable;
}
double UpdateCRC32(double crc, ByteArray *buf, double *crc_table, size_t crc_tableLength){
  double n, index;

  for(n = 0.0; n < ByteArrayLength(buf); n = n + 1.0){
    index = And4Byte(Xor4Byte(crc, GetByte(buf, n)), pow(2.0, 8.0) - 1.0);
    crc = Xor4Byte(crc_table[(int)(index)], floor(crc/pow(2.0, 8.0)));
  }

  return crc;
}
double CalculateCRC32(ByteArray *buf){
  double *crcTable;
  size_t crcTableLength;
  double b32max, value;

  crcTable = MakeCRC32Table(&crcTableLength);

  b32max = pow(2.0, 32.0) - 1.0;
  value = UpdateCRC32(b32max, buf, crcTable, crcTableLength);

  return Xor4Byte(value, b32max);
}
double CRC32OfInterval(ByteArray *data, double from, double length){
  ByteArray *crcBase;
  double i, crc;

  crcBase = CreateByteArray(length);

  for(i = 0.0; i < length; i = i + 1.0){
    SetByte(crcBase, i, GetByte(data, from + i));
  }

  crc = CalculateCRC32(crcBase);

  free(crcBase);

  return crc;
}
double test(){
  wchar_t *w;
  size_t wLength;
  ByteArray *d;
  double i, a, failures;

  w = L"The quick brown fox jumps over the lazy dog";
  wLength = wcslen(w);
  d = CreateByteArray((double)wLength);

  for(i = 0.0; i < (double)wLength; i = i + 1.0){
    SetByte(d, i, w[(int)(i)]);
  }

  a = CalculateCRC32(d);

  failures = 0.0;

  if(a == 1095738169.0){
  }else{
    failures = 1.0;
  }

  return failures;
}
double Negate(double x){
  return  -x;
}
double Positive(double x){
  return  +x;
}
double Factorial(double x){
  double i, f;

  f = 1.0;

  for(i = 2.0; i <= x; i = i + 1.0){
    f = f*i;
  }

  return f;
}
double Round(double x){
  return floor(x + 0.5);
}
double BankersRound(double x){
  double r;

  if(Absolute(x - Truncate(x)) == 0.5){
    if( !DivisibleBy(Round(x), 2.0) ){
      r = Round(x) - 1.0;
    }else{
      r = Round(x);
    }
  }else{
    r = Round(x);
  }

  return r;
}
double Ceil(double x){
  return ceil(x);
}
double Floor(double x){
  return floor(x);
}
double Truncate(double x){
  double t;

  if(x >= 0.0){
    t = floor(x);
  }else{
    t = ceil(x);
  }

  return t;
}
double Absolute(double x){
  return fabs(x);
}
double Logarithm(double x){
  return log10(x);
}
double NaturalLogarithm(double x){
  return log(x);
}
double Sin(double x){
  return sin(x);
}
double Cos(double x){
  return cos(x);
}
double Tan(double x){
  return tan(x);
}
double Asin(double x){
  return asin(x);
}
double Acos(double x){
  return acos(x);
}
double Atan(double x){
  return atan(x);
}
double Atan2(double y, double x){
  double a;

  /* Atan2 is an invalid operation when x = 0 and y = 0, but this method does not return errors. */
  a = 0.0;

  if(x > 0.0){
    a = Atan(y/x);
  }else if(x < 0.0 && y >= 0.0){
    a = Atan(y/x) + M_PI;
  }else if(x < 0.0 && y < 0.0){
    a = Atan(y/x) - M_PI;
  }else if(x == 0.0 && y > 0.0){
    a = M_PI/2.0;
  }else if(x == 0.0 && y < 0.0){
    a =  -M_PI/2.0;
  }

  return a;
}
double Squareroot(double x){
  return sqrt(x);
}
double Exp(double x){
  return exp(x);
}
_Bool DivisibleBy(double a, double b){
  return ((fmod(a, b)) == 0.0);
}
double Combinations(double n, double k){
  double i, j, c;

  c = 1.0;
  j = 1.0;
  i = n - k + 1.0;

  for(; i <= n; ){
    c = c*i;
    c = c/j;

    i = i + 1.0;
    j = j + 1.0;
  }

  return c;
}
double Permutations(double n, double k){
  double i, c;

  c = 1.0;

  for(i = n - k + 1.0; i <= n; i = i + 1.0){
    c = c*i;
  }

  return c;
}
_Bool EpsilonCompare(double a, double b, double epsilon){
  return fabs(a - b) < epsilon;
}
double GreatestCommonDivisor(double a, double b){
  double t;

  for(; b != 0.0; ){
    t = b;
    b = fmod(a, b);
    a = t;
  }

  return a;
}
double GCDWithSubtraction(double a, double b){
  double g;

  if(a == 0.0){
    g = b;
  }else{
    for(; b != 0.0; ){
      if(a > b){
        a = a - b;
      }else{
        b = b - a;
      }
    }

    g = a;
  }

  return g;
}
_Bool IsInteger(double a){
  return (a - floor(a)) == 0.0;
}
_Bool GreatestCommonDivisorWithCheck(double a, double b, NumberReference *gcdReference){
  _Bool success;
  double gcd;

  if(IsInteger(a) && IsInteger(b)){
    gcd = GreatestCommonDivisor(a, b);
    gcdReference->numberValue = gcd;
    success = true;
  }else{
    success = false;
  }

  return success;
}
double LeastCommonMultiple(double a, double b){
  double lcm;

  if(a > 0.0 && b > 0.0){
    lcm = fabs(a*b)/GreatestCommonDivisor(a, b);
  }else{
    lcm = 0.0;
  }

  return lcm;
}
double Sign(double a){
  double s;

  if(a > 0.0){
    s = 1.0;
  }else if(a < 0.0){
    s =  -1.0;
  }else{
    s = 0.0;
  }

  return s;
}
double Max(double a, double b){
  return fmax(a, b);
}
double Min(double a, double b){
  return fmin(a, b);
}
double Power(double a, double b){
  return pow(a, b);
}
double Gamma(double x){
  return LanczosApproximation(x);
}
double LogGamma(double x){
  return log(Gamma(x));
}
double LanczosApproximation(double z){
  double *p;
  size_t pLength;
  double i, y, t, x;

  p = (double*)calloc(sizeof(double) * (8.0), 1);
  pLength = 8.0;
  p[0] = 676.5203681218851;
  p[1] =  -1259.1392167224028;
  p[2] = 771.32342877765313;
  p[3] =  -176.61502916214059;
  p[4] = 12.507343278686905;
  p[5] =  -0.13857109526572012;
  p[6] = 9.9843695780195716e-6;
  p[7] = 1.5056327351493116e-7;

  if(z < 0.5){
    y = M_PI/(sin(M_PI*z)*LanczosApproximation(1.0 - z));
  }else{
    z = z - 1.0;
    x = 0.99999999999980993;
    for(i = 0.0; i < (double)pLength; i = i + 1.0){
      x = x + p[(int)(i)]/(z + i + 1.0);
    }
    t = z + (double)pLength - 0.5;
    y = sqrt(2.0*M_PI)*pow(t, z + 0.5)*exp( -t)*x;
  }

  return y;
}
double Beta(double x, double y){
  return Gamma(x)*Gamma(y)/Gamma(x + y);
}
double Sinh(double x){
  return (exp(x) - exp( -x))/2.0;
}
double Cosh(double x){
  return (exp(x) + exp( -x))/2.0;
}
double Tanh(double x){
  return Sinh(x)/Cosh(x);
}
double Cot(double x){
  return 1.0/tan(x);
}
double Sec(double x){
  return 1.0/cos(x);
}
double Csc(double x){
  return 1.0/sin(x);
}
double Coth(double x){
  return Cosh(x)/Sinh(x);
}
double Sech(double x){
  return 1.0/Cosh(x);
}
double Csch(double x){
  return 1.0/Sinh(x);
}
double Error(double x){
  double y, t, tau, c1, c2, c3, c4, c5, c6, c7, c8, c9, c10;

  if(x == 0.0){
    y = 0.0;
  }else if(x < 0.0){
    y =  -Error( -x);
  }else{
    c1 =  -1.26551223;
    c2 =  +1.00002368;
    c3 =  +0.37409196;
    c4 =  +0.09678418;
    c5 =  -0.18628806;
    c6 =  +0.27886807;
    c7 =  -1.13520398;
    c8 =  +1.48851587;
    c9 =  -0.82215223;
    c10 =  +0.17087277;

    t = 1.0/(1.0 + 0.5*fabs(x));

    tau = t*exp( -pow(x, 2.0) + c1 + t*(c2 + t*(c3 + t*(c4 + t*(c5 + t*(c6 + t*(c7 + t*(c8 + t*(c9 + t*c10)))))))));

    y = 1.0 - tau;
  }

  return y;
}
double ErrorInverse(double x){
  double y, a, t;

  a = (8.0*(M_PI - 3.0))/(3.0*M_PI*(4.0 - M_PI));

  t = 2.0/(M_PI*a) + log(1.0 - pow(x, 2.0))/2.0;
  y = Sign(x)*sqrt(sqrt(pow(t, 2.0) - log(1.0 - pow(x, 2.0))/a) - t);

  return y;
}
double FallingFactorial(double x, double n){
  double k, y;

  y = 1.0;

  for(k = 0.0; k <= n - 1.0; k = k + 1.0){
    y = y*(x - k);
  }

  return y;
}
double RisingFactorial(double x, double n){
  double k, y;

  y = 1.0;

  for(k = 0.0; k <= n - 1.0; k = k + 1.0){
    y = y*(x + k);
  }

  return y;
}
double Hypergeometric(double a, double b, double c, double z, double maxIterations, double precision){
  double y;

  if(fabs(z) >= 0.5){
    y = pow(1.0 - z,  -a)*HypergeometricDirect(a, c - b, c, z/(z - 1.0), maxIterations, precision);
  }else{
    y = HypergeometricDirect(a, b, c, z, maxIterations, precision);
  }

  return y;
}
double HypergeometricDirect(double a, double b, double c, double z, double maxIterations, double precision){
  double y, yp, n;
  _Bool done;

  y = 0.0;
  done = false;

  for(n = 0.0; n < maxIterations &&  !done ; n = n + 1.0){
    yp = RisingFactorial(a, n)*RisingFactorial(b, n)/RisingFactorial(c, n)*pow(z, n)/Factorial(n);
    if(fabs(yp) < precision){
      done = true;
    }
    y = y + yp;
  }

  return y;
}
double BernouilliNumber(double n){
  return AkiyamaTanigawaAlgorithm(n);
}
double AkiyamaTanigawaAlgorithm(double n){
  double m, j, B;
  double *A;
  size_t ALength;

  A = (double*)calloc(sizeof(double) * (n + 1.0), 1);
  ALength = n + 1.0;

  for(m = 0.0; m <= n; m = m + 1.0){
    A[(int)(m)] = 1.0/(m + 1.0);
    for(j = m; j >= 1.0; j = j - 1.0){
      A[(int)(j - 1.0)] = j*(A[(int)(j - 1.0)] - A[(int)(j)]);
    }
  }

  B = A[0];

  free(A);

  return B;
}
double And4Byte(double n1, double n2){
  return AndBytes(n1, n2, 4.0);
}
double And2Byte(double n1, double n2){
  return AndBytes(n1, n2, 2.0);
}
double AndByte(double n1, double n2){
  return AndBytes(n1, n2, 1.0);
}
double AndBytes(double n1, double n2, double bytes){
  double byteVal, result, i;

  byteVal = 1.0;
  result = 0.0;

  if(n1 >= 0.0 && n1 < pow(2.0, bytes*8.0) && n2 >= 0.0 && n2 < pow(2.0, bytes*8.0)){
    n1 = Truncate(n1);
    n2 = Truncate(n2);
    bytes = Truncate(bytes);

    for(i = 0.0; i < bytes*8.0; i = i + 1.0){
      if(fmod(n1, 2.0) == 1.0 && fmod(n2, 2.0) == 1.0){
        result = result + byteVal;
      }
      n1 = floor(n1/2.0);
      n2 = floor(n2/2.0);
      byteVal = byteVal*2.0;
    }
  }

  return result;
}
double Or4Byte(double n1, double n2){
  return OrBytes(n1, n2, 4.0);
}
double Or2Byte(double n1, double n2){
  return OrBytes(n1, n2, 2.0);
}
double OrByte(double n1, double n2){
  return OrBytes(n1, n2, 1.0);
}
double OrBytes(double n1, double n2, double bytes){
  double byteVal, result, i;

  byteVal = 1.0;
  result = 0.0;

  if(n1 >= 0.0 && n1 < pow(2.0, bytes*8.0) && n2 >= 0.0 && n2 < pow(2.0, bytes*8.0)){
    n1 = Truncate(n1);
    n2 = Truncate(n2);
    bytes = Truncate(bytes);

    for(i = 0.0; i < bytes*8.0; i = i + 1.0){
      if(fmod(n1, 2.0) == 1.0 || fmod(n2, 2.0) == 1.0){
        result = result + byteVal;
      }
      n1 = floor(n1/2.0);
      n2 = floor(n2/2.0);
      byteVal = byteVal*2.0;
    }
  }

  return result;
}
double Xor4Byte(double n1, double n2){
  return XorBytes(n1, n2, 4.0);
}
double Xor2Byte(double n1, double n2){
  return XorBytes(n1, n2, 2.0);
}
double XorByte(double n1, double n2){
  return XorBytes(n1, n2, 1.0);
}
double XorBytes(double n1, double n2, double bytes){
  double byteVal, result, i;

  byteVal = 1.0;
  result = 0.0;

  if(n1 >= 0.0 && n1 < pow(2.0, bytes*8.0) && n2 >= 0.0 && n2 < pow(2.0, bytes*8.0)){
    n1 = Truncate(n1);
    n2 = Truncate(n2);
    bytes = Truncate(bytes);

    for(i = 0.0; i < bytes*8.0; i = i + 1.0){
      if(fmod(n1, 2.0) != fmod(n2, 2.0)){
        result = result + byteVal;
      }
      n1 = floor(n1/2.0);
      n2 = floor(n2/2.0);
      byteVal = byteVal*2.0;
    }
  }

  return result;
}
double Not4Byte(double b){
  return NotBytes(b, 4.0);
}
double Not2Byte(double b){
  return NotBytes(b, 2.0);
}
double NotByte(double b){
  return NotBytes(b, 1.0);
}
double NotBytes(double b, double length){
  double result;

  result = 0.0;

  if(b >= 0.0 && b < pow(2.0, length*8.0)){
    b = Truncate(b);
    length = Truncate(length);

    result = pow(2.0, length*8.0) - b - 1.0;
  }

  return result;
}
double ShiftLeft4Byte(double b, double amount){
  return ShiftLeftBytes(b, amount, 4.0);
}
double ShiftLeft2Byte(double b, double amount){
  return ShiftLeftBytes(b, amount, 2.0);
}
double ShiftLeftByte(double b, double amount){
  return ShiftLeftBytes(b, amount, 1.0);
}
double ShiftLeftBytes(double b, double amount, double length){
  double result;

  result = 0.0;

  if(b >= 0.0 && b < pow(2.0, length*8.0) && amount >= 0.0 && amount <= length*8.0){
    b = Truncate(b);
    amount = Truncate(amount);

    result = b*pow(2.0, amount);
  }

  return result;
}
double ShiftRight4Byte(double b, double amount){
  return ShiftRightBytes(b, amount, 4.0);
}
double ShiftRight2Byte(double b, double amount){
  return ShiftRightBytes(b, amount, 2.0);
}
double ShiftRightByte(double b, double amount){
  return ShiftRightBytes(b, amount, 1.0);
}
double ShiftRightBytes(double b, double amount, double length){
  double result;

  result = 0.0;

  if(b >= 0.0 && b < pow(2.0, length*8.0) && amount >= 0.0 && amount <= length*8.0){
    b = Truncate(b);
    amount = Truncate(amount);

    result = Truncate(b/pow(2.0, amount));
  }

  return result;
}
double RotateLeft4Byte(double w, double n){
  double a;
  /*return (w << n) | (w >> (32 - n)); */
  /* Mask the upper bits first, then rotate. */
  a = And4Byte(w, Not4Byte(ShiftLeft4Byte(1.0, n) - 1.0));
  return Or4Byte(ShiftLeft4Byte(a, n), ShiftRight4Byte(w, (32.0 - n)));
}
double RotateRight4Bytes(double w, double n){
  double a;
  /* return (w >> d) | (w << (32 - n)); */
  /* Mask away the upper bits first, then perform the shift. */
  a = And4Byte(w, ShiftLeft4Byte(1.0, n) - 1.0);
  return Or4Byte(ShiftRight4Byte(w, n), ShiftLeft4Byte(a, 32.0 - n));
}
_Bool *CreateBooleanArrayFromNumber(size_t *returnArrayLength, double w, double size){
  _Bool *out;
  size_t outLength;
  double p, j;

  out = CreateBooleanArray(&outLength, size, false);

  j = 0.0;
  p = 1.0;
  for(; p < w; ){
    p = p*2.0;
    j = j + 1.0;
  }

  for(; j >= 0.0; j = j - 1.0){
    if(w >= p){
      w = w - p;
      if(j < size){
        out[(int)(size - 1.0 - j)] = true;
      }
    }
    p = p/2.0;
  }

  *returnArrayLength = outLength;
  return out;
}
double BooleanArrayToNumber(_Bool *bits, size_t bitsLength){
  double w, i, p;

  w = 0.0;
  p = 1.0;
  for(i = 31.0; i >= 0.0; i = i - 1.0){
    if(bits[(int)(i)]){
      w = w + p;
    }
    p = p*2.0;
  }

  return w;
}
_Bool *BooleanAnd(size_t *returnArrayLength, _Bool *a, size_t aLength, _Bool *b, size_t bLength){
  _Bool *out;
  size_t outLength;
  double i, length;

  length = (double)aLength;

  out = (_Bool*)calloc(sizeof(_Bool) * (length), 1);
  outLength = length;

  for(i = 0.0; i < length; i = i + 1.0){
    out[(int)(i)] = a[(int)(i)] && b[(int)(i)];
  }
  *returnArrayLength = outLength;
  return out;
}
_Bool *BooleanXor(size_t *returnArrayLength, _Bool *a, size_t aLength, _Bool *b, size_t bLength){
  _Bool *out;
  size_t outLength;
  double i, length;

  length = (double)aLength;

  out = (_Bool*)calloc(sizeof(_Bool) * (length), 1);
  outLength = length;

  for(i = 0.0; i < length; i = i + 1.0){
    if(a[(int)(i)] || b[(int)(i)]){
      if( !(a[(int)(i)] && b[(int)(i)]) ){
        out[(int)(i)] = true;
      }
    }
  }
  *returnArrayLength = outLength;
  return out;
}
_Bool *BooleanNot(size_t *returnArrayLength, _Bool *a, size_t aLength){
  _Bool *out;
  size_t outLength;
  double i, length;

  length = (double)aLength;

  out = (_Bool*)calloc(sizeof(_Bool) * (length), 1);
  outLength = length;

  for(i = 0.0; i < length; i = i + 1.0){
    out[(int)(i)] =  !a[(int)(i)] ;
  }
  *returnArrayLength = outLength;
  return out;
}
_Bool *ShiftBitsRight4Byte(size_t *returnArrayLength, _Bool *w, size_t wLength, double n){
  _Bool *wb;
  size_t wbLength;
  _Bool *ob;
  size_t obLength;
  double i, it;
  _Bool f;
  f = false;

  if(n == 0.0){
    ob = w;
    obLength = wLength;
  }else{
    wb = w;
    wbLength = wLength;
    ob = (_Bool*)calloc(sizeof(_Bool) * (32.0), 1);
    obLength = 32.0;

    for(i = 0.0; i < 32.0; i = i + 1.0){
      it = i - n;

      if(it < 0.0){
        f = false;
      }else{
        f = wb[(int)(it)];
      }

      ob[(int)(i)] = f;
    }
  }

  *returnArrayLength = obLength;
  return ob;
}
double ReadNextBit(double *data, size_t dataLength, NumberReference *nextbit){
  double bytenr, bitnumber, bit, b;

  bytenr = floor(nextbit->numberValue/8.0);
  bitnumber = fmod(nextbit->numberValue, 8.0);

  b = data[(int)(bytenr)];

  bit = fmod(floor(b/pow(2.0, bitnumber)), 2.0);

  nextbit->numberValue = nextbit->numberValue + 1.0;

  return bit;
}
double BitExtract(double b, double fromInc, double toInc){
  return fmod(floor(b/pow(2.0, fromInc)), pow(2.0, toInc + 1.0 - fromInc));
}
double ReadBitRange(double *data, size_t dataLength, NumberReference *nextbit, double length){
  double startbyte, endbyte;
  double startbit, endbit;
  double number, i;

  number = 0.0;

  startbyte = floor(nextbit->numberValue/8.0);
  endbyte = floor((nextbit->numberValue + length)/8.0);

  startbit = fmod(nextbit->numberValue, 8.0);
  endbit = fmod(nextbit->numberValue + length - 1.0, 8.0);

  if(startbyte == endbyte){
    number = BitExtract(data[(int)(startbyte)], startbit, endbit);
  }

  nextbit->numberValue = nextbit->numberValue + length;

  return number;
}
void SkipToBoundary(NumberReference *nextbit){
  double skip;

  skip = 8.0 - fmod(nextbit->numberValue, 8.0);
  nextbit->numberValue = nextbit->numberValue + skip;
}
double ReadNextByteBoundary(double *data, size_t dataLength, NumberReference *nextbit){
  double bytenr, b;

  bytenr = floor(nextbit->numberValue/8.0);
  b = data[(int)(bytenr)];
  nextbit->numberValue = nextbit->numberValue + 8.0;

  return b;
}
double Read2bytesByteBoundary(double *data, size_t dataLength, NumberReference *nextbit){
  double r;

  r = 0.0;
  r = r + pow(2.0, 8.0)*ReadNextByteBoundary(data, dataLength, nextbit);
  r = r + ReadNextByteBoundary(data, dataLength, nextbit);

  return r;
}
ByteArray *ReadXbytes(ByteArray *data, NumberReference *position, double length){
  ByteArray *r;
  double i;

  r = CreateByteArray(length);

  for(i = 0.0; i < length; i = i + 1.0){
    r->bytes[(int)(i)] = ReadByte(data, position);
  }

  return r;
}
double Read4bytesBE(ByteArray *data, NumberReference *position){
  double r;

  r = 0.0;
  r = r + pow(2.0, 24.0)*ReadByte(data, position);
  r = r + pow(2.0, 16.0)*ReadByte(data, position);
  r = r + pow(2.0, 8.0)*ReadByte(data, position);
  r = r + ReadByte(data, position);

  return r;
}
double Read2bytesBE(ByteArray *data, NumberReference *position){
  double r;

  r = 0.0;
  r = r + pow(2.0, 8.0)*ReadByte(data, position);
  r = r + ReadByte(data, position);

  return r;
}
double ReadByte(ByteArray *data, NumberReference *position){
  double next;

  next = data->bytes[(int)(position->numberValue)];
  position->numberValue = position->numberValue + 1.0;

  return next;
}
double Read4bytesLE(ByteArray *data, NumberReference *position){
  double r;

  r = 0.0;
  r = r + ReadByte(data, position);
  r = r + pow(2.0, 8.0)*ReadByte(data, position);
  r = r + pow(2.0, 16.0)*ReadByte(data, position);
  r = r + pow(2.0, 24.0)*ReadByte(data, position);

  return r;
}
void WriteByte(ByteArray *data, double b, NumberReference *position){
  data->bytes[(int)(position->numberValue)] = b;
  position->numberValue = position->numberValue + 1.0;
}
void Write2BytesLE(ByteArray *data, double b, NumberReference *position){
  data->bytes[(int)(position->numberValue)] = BytesRound(fmod(b, pow(2.0, 8.0)));
  position->numberValue = position->numberValue + 1.0;
  data->bytes[(int)(position->numberValue)] = fmod(floor(b/pow(2.0, 8.0)), pow(2.0, 8.0));
  position->numberValue = position->numberValue + 1.0;
}
void Write4BytesLE(ByteArray *data, double b, NumberReference *position){
  data->bytes[(int)(position->numberValue)] = BytesRound(fmod(b, pow(2.0, 8.0)));
  position->numberValue = position->numberValue + 1.0;
  data->bytes[(int)(position->numberValue)] = fmod(floor(b/pow(2.0, 8.0)), pow(2.0, 8.0));
  position->numberValue = position->numberValue + 1.0;
  data->bytes[(int)(position->numberValue)] = fmod(floor(b/pow(2.0, 16.0)), pow(2.0, 8.0));
  position->numberValue = position->numberValue + 1.0;
  data->bytes[(int)(position->numberValue)] = fmod(floor(b/pow(2.0, 24.0)), pow(2.0, 8.0));
  position->numberValue = position->numberValue + 1.0;
}
void Write2BytesBE(ByteArray *data, double b, NumberReference *position){
  data->bytes[(int)(position->numberValue)] = fmod(floor(b/pow(2.0, 8.0)), pow(2.0, 8.0));
  position->numberValue = position->numberValue + 1.0;
  data->bytes[(int)(position->numberValue)] = BytesRound(fmod(b, pow(2.0, 8.0)));
  position->numberValue = position->numberValue + 1.0;
}
void Write4BytesBE(ByteArray *data, double b, NumberReference *position){
  data->bytes[(int)(position->numberValue)] = fmod(floor(b/pow(2.0, 24.0)), pow(2.0, 8.0));
  position->numberValue = position->numberValue + 1.0;
  data->bytes[(int)(position->numberValue)] = fmod(floor(b/pow(2.0, 16.0)), pow(2.0, 8.0));
  position->numberValue = position->numberValue + 1.0;
  data->bytes[(int)(position->numberValue)] = fmod(floor(b/pow(2.0, 8.0)), pow(2.0, 8.0));
  position->numberValue = position->numberValue + 1.0;
  data->bytes[(int)(position->numberValue)] = BytesRound(fmod(b, pow(2.0, 8.0)));
  position->numberValue = position->numberValue + 1.0;
}
void WriteStringBytes(ByteArray *data, wchar_t *cs, size_t csLength, NumberReference *position){
  double i, v;

  for(i = 0.0; i < (double)csLength; i = i + 1.0){
    v = cs[(int)(i)];
    WriteByte(data, v, position);
  }
}
double BytesRound(double x){
  return floor(x + 0.5);
}
double *ByteArrayToNumberArray(size_t *returnArrayLength, ByteArray *src){
  double *dst;
  size_t dstLength;
  double i, len;

  len = (double)src->bytesLength;
  dst = (double*)calloc(sizeof(double) * (len), 1);
  dstLength = len;
  for(i = 0.0; i < len; i = i + 1.0){
    dst[(int)(i)] = src->bytes[(int)(i)];
  }

  *returnArrayLength = dstLength;
  return dst;
}
ByteArray *NumberArrayToByteArray(double *src, size_t srcLength){
  ByteArray *dst;
  double i, len;

  len = (double)srcLength;
  dst = (ByteArray *)calloc(sizeof(ByteArray), 1);
  dst->bytes = (double*)calloc(sizeof(double) * (len), 1);
  dst->bytesLength = len;
  for(i = 0.0; i < len; i = i + 1.0){
    dst->bytes[(int)(i)] = src[(int)(i)];
  }

  return dst;
}
_Bool ByteArraysEqual(ByteArray *a, ByteArray *b){
  _Bool equal;
  double i;

  equal = true;
  if((double)a->bytesLength == (double)b->bytesLength){
    for(i = 0.0; i < (double)a->bytesLength && equal; i = i + 1.0){
      if(a->bytes[(int)(i)] != b->bytes[(int)(i)]){
        equal = false;
      }
    }
  }else{
    equal = false;
  }

  return equal;
}
ByteArray *CopyByteArray(ByteArray *a){
  double i;
  ByteArray *n;

  n = (ByteArray *)calloc(sizeof(ByteArray), 1);
  n->bytes = (double*)calloc(sizeof(double) * ((double)a->bytesLength), 1);
  n->bytesLength = (double)a->bytesLength;

  for(i = 0.0; i < (double)a->bytesLength; i = i + 1.0){
    n->bytes[(int)(i)] = a->bytes[(int)(i)];
  }

  return n;
}
double ByteArrayLength(ByteArray *response){
  return (double)response->bytesLength;
}
ByteArray *CreateAndFillByteArray(double length, double value){
  ByteArray *bytes;
  double i;

  bytes = (ByteArray *)calloc(sizeof(ByteArray), 1);
  bytes->bytes = (double*)calloc(sizeof(double) * (length), 1);
  bytes->bytesLength = length;

  for(i = 0.0; i < length; i = i + 1.0){
    bytes->bytes[(int)(i)] = value;
  }

  return bytes;
}
ByteArray *CreateByteArray(double length){
  ByteArray *bytes;

  bytes = (ByteArray *)calloc(sizeof(ByteArray), 1);
  bytes->bytes = (double*)calloc(sizeof(double) * (length), 1);
  bytes->bytesLength = length;

  return bytes;
}
void SetByte(ByteArray *array, double index, double value){
  array->bytes[(int)(index)] = value;
}
double GetByte(ByteArray *array, double index){
  return array->bytes[(int)(index)];
}
void AssertByteArraysEqual(ByteArray *a, ByteArray *b, NumberReference *failures){
  double i;

  if((double)a->bytesLength == (double)b->bytesLength){
    for(i = 0.0; i < (double)a->bytesLength; i = i + 1.0){
      if(GetByte(a, i) != GetByte(b, i)){
        failures->numberValue = failures->numberValue + 1.0;
      }
    }
  }else{
    failures->numberValue = failures->numberValue + 1.0;
  }
}
void FreeByteArray(ByteArray *byteArray){
  free(byteArray->bytes);
  free(byteArray);
}
_Bool CopyByteArrayRange(ByteArray *a, double from, double to, ByteArray *b){
  double i, length;
  double *n;
  size_t nLength;
  _Bool success;

  if(from >= 0.0 && from <= (double)a->bytesLength && to >= 0.0 && to <= (double)a->bytesLength && from <= to){
    length = to - from;
    n = (double*)calloc(sizeof(double) * (length), 1);
    nLength = length;

    for(i = 0.0; i < length; i = i + 1.0){
      n[(int)(i)] = a->bytes[(int)(from + i)];
    }

    b->bytes = n;
    b->bytesLength = nLength;
    success = true;
  }else{
    success = false;
  }

  return success;
}
wchar_t *BytesToTextBase16(size_t *returnArrayLength, double *bytes, size_t bytesLength){
  StringReference **comb;
  size_t combLength;
  double i, v;
  wchar_t *r;
  size_t rLength;

  r = (wchar_t*)calloc(sizeof(wchar_t) * ((double)bytesLength*2.0), 1);
  rLength = (double)bytesLength*2.0;
  comb = GenerateBase16ByteCombinations(&combLength);

  for(i = 0.0; i < (double)bytesLength; i = i + 1.0){
    v = bytes[(int)(i)];
    r[(int)(2.0*i + 0.0)] = comb[(int)(v)]->string[0];
    r[(int)(2.0*i + 1.0)] = comb[(int)(v)]->string[1];
  }

  FreeBase64ByteCombinations(comb, combLength);

  *returnArrayLength = rLength;
  return r;
}
double *TextToBytesBase16(size_t *returnArrayLength, wchar_t *string, size_t stringLength){
  StringReference **comb;
  size_t combLength;
  double i, n, c, d;
  double *r;
  size_t rLength;
  double *reverseBase16;
  size_t reverseBase16Length;
  wchar_t *codes;
  size_t codesLength;
  wchar_t ch;

  codes = L"0123456789ABCDEF";
  codesLength = wcslen(codes);

  reverseBase16 = (double*)calloc(sizeof(double) * (128.0), 1);
  reverseBase16Length = 128.0;
  for(i = 0.0; i < (double)codesLength; i = i + 1.0){
    n = codes[(int)(i)];
    reverseBase16[(int)(n)] = i;
  }

  if(fmod((double)stringLength, 2.0) == 0.0){
    r = (double*)calloc(sizeof(double) * ((double)stringLength/2.0), 1);
    rLength = (double)stringLength/2.0;
    comb = GenerateBase16ByteCombinations(&combLength);

    for(i = 0.0; i < (double)stringLength/2.0; i = i + 1.0){
      c = string[(int)(2.0*i + 0.0)];
      d = string[(int)(2.0*i + 1.0)];

      n = reverseBase16[(int)(c)]*16.0 + reverseBase16[(int)(d)];

      r[(int)(i)] = n;
    }

    FreeBase64ByteCombinations(comb, combLength);
  }else{
    r = (double*)calloc(sizeof(double) * (0.0), 1);
    rLength = 0.0;
  }

  free(reverseBase16);

  *returnArrayLength = rLength;
  return r;
}
void FreeBase64ByteCombinations(StringReference **comb, size_t combLength){
  double i;
  for(i = 0.0; i < 256.0; i = i + 1.0){
    FreeStringReference(comb[(int)(i)]);
  }
  free(comb);
}
StringReference **GenerateBase16ByteCombinations(size_t *returnArrayLength){
  StringReference **comb;
  size_t combLength;
  wchar_t *codes;
  size_t codesLength;
  double i, j;
  comb = (StringReference**)calloc(sizeof(StringReference) * (256.0), 1);
  combLength = 256.0;

  codes = L"0123456789ABCDEF";
  codesLength = wcslen(codes);

  for(i = 0.0; i < 256.0; i = i + 1.0){
    comb[(int)(i)] = (StringReference *)calloc(sizeof(StringReference), 1);
    comb[(int)(i)]->string = (wchar_t*)calloc(sizeof(wchar_t) * (2.0), 1);
    comb[(int)(i)]->stringLength = 2.0;
  }

  for(j = 0.0; j < 16.0; j = j + 1.0){
    for(i = 0.0; i < 16.0; i = i + 1.0){
      comb[(int)(j*16.0 + i)]->string[1] = codes[(int)(i)];
      comb[(int)(j*16.0 + i)]->string[0] = codes[(int)(j)];
    }
  }

  *returnArrayLength = combLength;
  return comb;
}
BooleanReference *CreateBooleanReference(_Bool value){
  BooleanReference *ref;

  ref = (BooleanReference *)calloc(sizeof(BooleanReference), 1);
  ref->booleanValue = value;

  return ref;
}
BooleanArrayReference *CreateBooleanArrayReference(_Bool *value, size_t valueLength){
  BooleanArrayReference *ref;

  ref = (BooleanArrayReference *)calloc(sizeof(BooleanArrayReference), 1);
  ref->booleanArray = value;
  ref->booleanArrayLength = valueLength;

  return ref;
}
BooleanArrayReference *CreateBooleanArrayReferenceLengthValue(double length, _Bool value){
  BooleanArrayReference *ref;
  double i;

  ref = (BooleanArrayReference *)calloc(sizeof(BooleanArrayReference), 1);
  ref->booleanArray = (_Bool*)calloc(sizeof(_Bool) * (length), 1);
  ref->booleanArrayLength = length;

  for(i = 0.0; i < length; i = i + 1.0){
    ref->booleanArray[(int)(i)] = value;
  }

  return ref;
}
void FreeBooleanArrayReference(BooleanArrayReference *booleanArrayReference){
  free(booleanArrayReference->booleanArray);
  free(booleanArrayReference);
}
CharacterReference *CreateCharacterReference(wchar_t value){
  CharacterReference *ref;

  ref = (CharacterReference *)calloc(sizeof(CharacterReference), 1);
  ref->characterValue = value;

  return ref;
}
NumberReference *CreateNumberReference(double value){
  NumberReference *ref;

  ref = (NumberReference *)calloc(sizeof(NumberReference), 1);
  ref->numberValue = value;

  return ref;
}
NumberArrayReference *CreateNumberArrayReference(double *value, size_t valueLength){
  NumberArrayReference *ref;

  ref = (NumberArrayReference *)calloc(sizeof(NumberArrayReference), 1);
  ref->numberArray = value;
  ref->numberArrayLength = valueLength;

  return ref;
}
NumberArrayReference *CreateNumberArrayReferenceLengthValue(double length, double value){
  NumberArrayReference *ref;
  double i;

  ref = (NumberArrayReference *)calloc(sizeof(NumberArrayReference), 1);
  ref->numberArray = (double*)calloc(sizeof(double) * (length), 1);
  ref->numberArrayLength = length;

  for(i = 0.0; i < length; i = i + 1.0){
    ref->numberArray[(int)(i)] = value;
  }

  return ref;
}
void FreeNumberArrayReference(NumberArrayReference *numberArrayReference){
  free(numberArrayReference->numberArray);
  free(numberArrayReference);
}
StringReference *CreateStringReference(wchar_t *value, size_t valueLength){
  StringReference *ref;

  ref = (StringReference *)calloc(sizeof(StringReference), 1);
  ref->string = value;
  ref->stringLength = valueLength;

  return ref;
}
StringReference *CreateStringReferenceLengthValue(double length, wchar_t value){
  StringReference *ref;
  double i;

  ref = (StringReference *)calloc(sizeof(StringReference), 1);
  ref->string = (wchar_t*)calloc(sizeof(wchar_t) * (length), 1);
  ref->stringLength = length;

  for(i = 0.0; i < length; i = i + 1.0){
    ref->string[(int)(i)] = value;
  }

  return ref;
}
void FreeStringReference(StringReference *stringReference){
  free(stringReference->string);
  free(stringReference);
}
StringArrayReference *CreateStringArrayReference(StringReference **strings, size_t stringsLength){
  StringArrayReference *ref;

  ref = (StringArrayReference *)calloc(sizeof(StringArrayReference), 1);
  ref->stringArray = strings;
  ref->stringArrayLength = stringsLength;

  return ref;
}
StringArrayReference *CreateStringArrayReferenceLengthValue(double length, wchar_t *value, size_t valueLength){
  StringArrayReference *ref;
  double i;

  ref = (StringArrayReference *)calloc(sizeof(StringArrayReference), 1);
  ref->stringArray = (StringReference**)calloc(sizeof(StringReference) * (length), 1);
  ref->stringArrayLength = length;

  for(i = 0.0; i < length; i = i + 1.0){
    ref->stringArray[(int)(i)] = CreateStringReference(value, valueLength);
  }

  return ref;
}
void FreeStringArrayReference(StringArrayReference *stringArrayReference){
  double i;

  for(i = 0.0; i < (double)stringArrayReference->stringArrayLength; i = i + 1.0){
    free(stringArrayReference->stringArray[(int)(i)]);
  }
  free(stringArrayReference->stringArray);
  free(stringArrayReference);
}
double *StringToNumberArray(size_t *returnArrayLength, wchar_t *string, size_t stringLength){
  double i;
  double *array;
  size_t arrayLength;

  array = (double*)calloc(sizeof(double) * ((double)stringLength), 1);
  arrayLength = (double)stringLength;

  for(i = 0.0; i < (double)stringLength; i = i + 1.0){
    array[(int)(i)] = string[(int)(i)];
  }
  *returnArrayLength = arrayLength;
  return array;
}
wchar_t *NumberArrayToString(size_t *returnArrayLength, double *array, size_t arrayLength){
  double i;
  wchar_t *string;
  size_t stringLength;

  string = (wchar_t*)calloc(sizeof(wchar_t) * ((double)arrayLength), 1);
  stringLength = (double)arrayLength;

  for(i = 0.0; i < (double)arrayLength; i = i + 1.0){
    string[(int)(i)] = array[(int)(i)];
  }
  *returnArrayLength = stringLength;
  return string;
}
_Bool NumberArraysEqual(double *a, size_t aLength, double *b, size_t bLength){
  _Bool equal;
  double i;

  equal = true;
  if((double)aLength == (double)bLength){
    for(i = 0.0; i < (double)aLength && equal; i = i + 1.0){
      if(a[(int)(i)] != b[(int)(i)]){
        equal = false;
      }
    }
  }else{
    equal = false;
  }

  return equal;
}
_Bool BooleanArraysEqual(_Bool *a, size_t aLength, _Bool *b, size_t bLength){
  _Bool equal;
  double i;

  equal = true;
  if((double)aLength == (double)bLength){
    for(i = 0.0; i < (double)aLength && equal; i = i + 1.0){
      if(a[(int)(i)] != b[(int)(i)]){
        equal = false;
      }
    }
  }else{
    equal = false;
  }

  return equal;
}
_Bool StringsEqual(wchar_t *a, size_t aLength, wchar_t *b, size_t bLength){
  _Bool equal;
  double i;

  equal = true;
  if((double)aLength == (double)bLength){
    for(i = 0.0; i < (double)aLength && equal; i = i + 1.0){
      if(a[(int)(i)] != b[(int)(i)]){
        equal = false;
      }
    }
  }else{
    equal = false;
  }

  return equal;
}
void FillNumberArray(double *a, size_t aLength, double value){
  double i;

  for(i = 0.0; i < (double)aLength; i = i + 1.0){
    a[(int)(i)] = value;
  }
}
void FillString(wchar_t *a, size_t aLength, wchar_t value){
  double i;

  for(i = 0.0; i < (double)aLength; i = i + 1.0){
    a[(int)(i)] = value;
  }
}
void FillBooleanArray(_Bool *a, size_t aLength, _Bool value){
  double i;

  for(i = 0.0; i < (double)aLength; i = i + 1.0){
    a[(int)(i)] = value;
  }
}
_Bool FillNumberArrayRange(double *a, size_t aLength, double value, double from, double to){
  double i, length;
  _Bool success;

  if(from >= 0.0 && from <= (double)aLength && to >= 0.0 && to <= (double)aLength && from <= to){
    length = to - from;
    for(i = 0.0; i < length; i = i + 1.0){
      a[(int)(from + i)] = value;
    }

    success = true;
  }else{
    success = false;
  }

  return success;
}
_Bool FillBooleanArrayRange(_Bool *a, size_t aLength, _Bool value, double from, double to){
  double i, length;
  _Bool success;

  if(from >= 0.0 && from <= (double)aLength && to >= 0.0 && to <= (double)aLength && from <= to){
    length = to - from;
    for(i = 0.0; i < length; i = i + 1.0){
      a[(int)(from + i)] = value;
    }

    success = true;
  }else{
    success = false;
  }

  return success;
}
_Bool FillStringRange(wchar_t *a, size_t aLength, wchar_t value, double from, double to){
  double i, length;
  _Bool success;

  if(from >= 0.0 && from <= (double)aLength && to >= 0.0 && to <= (double)aLength && from <= to){
    length = to - from;
    for(i = 0.0; i < length; i = i + 1.0){
      a[(int)(from + i)] = value;
    }

    success = true;
  }else{
    success = false;
  }

  return success;
}
double *CopyNumberArray(size_t *returnArrayLength, double *a, size_t aLength){
  double i;
  double *n;
  size_t nLength;

  n = (double*)calloc(sizeof(double) * ((double)aLength), 1);
  nLength = (double)aLength;

  for(i = 0.0; i < (double)aLength; i = i + 1.0){
    n[(int)(i)] = a[(int)(i)];
  }

  *returnArrayLength = nLength;
  return n;
}
_Bool *CopyBooleanArray(size_t *returnArrayLength, _Bool *a, size_t aLength){
  double i;
  _Bool *n;
  size_t nLength;

  n = (_Bool*)calloc(sizeof(_Bool) * ((double)aLength), 1);
  nLength = (double)aLength;

  for(i = 0.0; i < (double)aLength; i = i + 1.0){
    n[(int)(i)] = a[(int)(i)];
  }

  *returnArrayLength = nLength;
  return n;
}
wchar_t *CopyString(size_t *returnArrayLength, wchar_t *a, size_t aLength){
  double i;
  wchar_t *n;
  size_t nLength;

  n = (wchar_t*)calloc(sizeof(wchar_t) * ((double)aLength), 1);
  nLength = (double)aLength;

  for(i = 0.0; i < (double)aLength; i = i + 1.0){
    n[(int)(i)] = a[(int)(i)];
  }

  *returnArrayLength = nLength;
  return n;
}
_Bool CopyNumberArrayRange(double *a, size_t aLength, double from, double to, NumberArrayReference *copyReference){
  double i, length;
  double *n;
  size_t nLength;
  _Bool success;

  if(from >= 0.0 && from <= (double)aLength && to >= 0.0 && to <= (double)aLength && from <= to){
    length = to - from;
    n = (double*)calloc(sizeof(double) * (length), 1);
    nLength = length;

    for(i = 0.0; i < length; i = i + 1.0){
      n[(int)(i)] = a[(int)(from + i)];
    }

    copyReference->numberArray = n;
    copyReference->numberArrayLength = nLength;
    success = true;
  }else{
    success = false;
  }

  return success;
}
_Bool CopyBooleanArrayRange(_Bool *a, size_t aLength, double from, double to, BooleanArrayReference *copyReference){
  double i, length;
  _Bool *n;
  size_t nLength;
  _Bool success;

  if(from >= 0.0 && from <= (double)aLength && to >= 0.0 && to <= (double)aLength && from <= to){
    length = to - from;
    n = (_Bool*)calloc(sizeof(_Bool) * (length), 1);
    nLength = length;

    for(i = 0.0; i < length; i = i + 1.0){
      n[(int)(i)] = a[(int)(from + i)];
    }

    copyReference->booleanArray = n;
    copyReference->booleanArrayLength = nLength;
    success = true;
  }else{
    success = false;
  }

  return success;
}
_Bool CopyStringRange(wchar_t *a, size_t aLength, double from, double to, StringReference *copyReference){
  double i, length;
  wchar_t *n;
  size_t nLength;
  _Bool success;

  if(from >= 0.0 && from <= (double)aLength && to >= 0.0 && to <= (double)aLength && from <= to){
    length = to - from;
    n = (wchar_t*)calloc(sizeof(wchar_t) * (length), 1);
    nLength = length;

    for(i = 0.0; i < length; i = i + 1.0){
      n[(int)(i)] = a[(int)(from + i)];
    }

    copyReference->string = n;
    copyReference->stringLength = nLength;
    success = true;
  }else{
    success = false;
  }

  return success;
}
_Bool IsLastElement(double length, double index){
  return index + 1.0 == length;
}
double *CreateNumberArray(size_t *returnArrayLength, double length, double value){
  double *array;
  size_t arrayLength;

  array = (double*)calloc(sizeof(double) * (length), 1);
  arrayLength = length;
  FillNumberArray(array, arrayLength, value);

  *returnArrayLength = arrayLength;
  return array;
}
_Bool *CreateBooleanArray(size_t *returnArrayLength, double length, _Bool value){
  _Bool *array;
  size_t arrayLength;

  array = (_Bool*)calloc(sizeof(_Bool) * (length), 1);
  arrayLength = length;
  FillBooleanArray(array, arrayLength, value);

  *returnArrayLength = arrayLength;
  return array;
}
wchar_t *CreateString(size_t *returnArrayLength, double length, wchar_t value){
  wchar_t *array;
  size_t arrayLength;

  array = (wchar_t*)calloc(sizeof(wchar_t) * (length), 1);
  arrayLength = length;
  FillString(array, arrayLength, value);

  *returnArrayLength = arrayLength;
  return array;
}
void SwapElementsOfNumberArray(double *A, size_t ALength, double ai, double bi){
  double tmp;

  tmp = A[(int)(ai)];
  A[(int)(ai)] = A[(int)(bi)];
  A[(int)(bi)] = tmp;
}
void SwapElementsOfStringArray(StringArrayReference *A, double ai, double bi){
  StringReference *tmp;

  tmp = A->stringArray[(int)(ai)];
  A->stringArray[(int)(ai)] = A->stringArray[(int)(bi)];
  A->stringArray[(int)(bi)] = tmp;
}
void ReverseNumberArray(double *array, size_t arrayLength){
  double i;

  for(i = 0.0; i < (double)arrayLength/2.0; i = i + 1.0){
    SwapElementsOfNumberArray(array, arrayLength, i, (double)arrayLength - i - 1.0);
  }
}

