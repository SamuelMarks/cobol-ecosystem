      * @file csrd2002-typedefs.cpy
      * @module cobol_serde_era2002
      * @brief ISO/IEC 1989:2002 (COBOL-2002) IS TYPEDEF STRONG handle
      * and record definitions using standard ISO BINARY-LONG types.

       >>IF CSRD-ISO-OO-COMPILER IS DEFINED
      * @typedef CSRD2002-HDL-PTR-T Strongly-typed opaque handle ptr.
       01  CSRD2002-HDL-PTR-T           IS TYPEDEF STRONG USAGE POINTER.
      * @typedef CSRD2002-STATUS-T Strongly-typed error enum status.
       01  CSRD2002-STATUS-T            IS TYPEDEF STRONG
                                        USAGE BINARY-LONG.
      * @typedef CSRD2002-U32-T Strongly-typed 32-bit unsigned length.
       01  CSRD2002-U32-T               IS TYPEDEF STRONG
                                        USAGE BINARY-LONG UNSIGNED.
       >>ELSE
      * @typedef CSRD2002-HDL-PTR-T Typed opaque handle pointer.
       01  CSRD2002-HDL-PTR-T           IS TYPEDEF USAGE POINTER.
      * @typedef CSRD2002-STATUS-T Typed cobol_serde_error_t status.
       01  CSRD2002-STATUS-T            IS TYPEDEF USAGE BINARY-LONG.
      * @typedef CSRD2002-U32-T Typed 32-bit unsigned length/capacity.
       01  CSRD2002-U32-T               IS TYPEDEF
                                        USAGE BINARY-LONG UNSIGNED.
       >>END-IF
      * @typedef CSRD2002-WIRE-OPTS-T 16-byte wire_opts_t mirror.
       01  CSRD2002-WIRE-OPTS-T         IS TYPEDEF.
      * @field CSRD2002-WO-CP Codepage selector (6 = UTF16BE).
           05 CSRD2002-WO-CP            USAGE BINARY-LONG VALUE 0.
      * @field CSRD2002-WO-BE Big-endian flag (1 = big-endian).
           05 CSRD2002-WO-BE            USAGE BINARY-LONG VALUE 0.
      * @field CSRD2002-WO-RND Rounding mode selector.
           05 CSRD2002-WO-RND           USAGE BINARY-LONG VALUE 1.
      * @field CSRD2002-WO-CASE Naming case convention.
           05 CSRD2002-WO-CASE          USAGE BINARY-LONG VALUE 0.
      * @typedef CSRD2002-TYPE-INFO-T 16-byte type_info_t mirror.
       01  CSRD2002-TYPE-INFO-T         IS TYPEDEF.
      * @field CSRD2002-TI-SIZE Wire byte size of one record.
           05 CSRD2002-TI-SIZE          USAGE BINARY-LONG UNSIGNED
                                        VALUE 0.
      * @field CSRD2002-TI-FIELDS Number of serialized fields.
           05 CSRD2002-TI-FIELDS        USAGE BINARY-LONG UNSIGNED
                                        VALUE 0.
      * @field CSRD2002-TI-OCCURS Maximum OCCURS cardinality.
           05 CSRD2002-TI-OCCURS        USAGE BINARY-LONG UNSIGNED
                                        VALUE 0.
      * @field CSRD2002-TI-FLAGS Descriptor bit-flags.
           05 CSRD2002-TI-FLAGS         USAGE BINARY-LONG UNSIGNED
                                        VALUE 0.
