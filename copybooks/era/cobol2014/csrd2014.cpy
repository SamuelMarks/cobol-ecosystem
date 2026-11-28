*> @file csrd2014.cpy
*> @module cobol_serde_era2014
*> @brief ISO/IEC 1989:2014 (COBOL-2014) Copybook exercising IEEE 754-2008
*> FLOAT-DECIMAL-16 / FLOAT-DECIMAL-34 and dynamic-capacity array items.

*> @record CSRD2014-METRICS COBOL-2014 decimal floating-point metrics.
01 CSRD2014-METRICS.
   *> @field CSRD2014-RATE64 IEEE 754 decimal64 rate.
   05 CSRD2014-RATE64                   USAGE FLOAT-DECIMAL-16 VALUE 3.14159.
   *> @field CSRD2014-TOTAL128 IEEE 754 decimal128 high-precision sum.
   05 CSRD2014-TOTAL128                 USAGE FLOAT-DECIMAL-34
                                        VALUE 12345678901234567890.125.
   *> @field CSRD2014-PADDED Padded label for FUNCTION TRIM verification.
   05 CSRD2014-PADDED                   PIC X(20) VALUE "   COBOL-2014   ".

*> @record CSRD2014-TAGS Scalar array for JSON & PostgreSQL ARRAY[...] serde.
01 CSRD2014-TAGS.
   *> @field CSRD2014-TAG-ELEM 6-byte tag element.
   05 CSRD2014-TAG-ELEM                 PIC X(6) OCCURS 3 TIMES.
