# Enum & Level-`88` Condition Serde Guide

**Module I** ([`src/cobol_serde_enum.c`](../src/cobol_serde_enum.c)) bridges C/REST/SQL enumerations and COBOL level-`88` condition names (`VALUE` literals and `THRU` ranges) over `c_cdd/reflect.h` (`cdd_enum_info` and `cdd_enum_variant_info`).

---

## 1. Two Ways to Build an Enum Descriptor (`cobol_serde_enum_t` / `CSRD-ENUM-HDL`)

### 1.1 Automatic Extraction from a COBOL Copybook (`CSRD-ENUM-FR-CPY`)
Point `cobol_serde_enum_from_copybook` at any Free-format or Fixed-80 Copybook field carrying level-`88` conditions:

```cobol
01 ORDER-REC.
   05 ORD-STATUS         PIC X(1).
      88 ORD-PENDING     VALUE 'P'.
      88 ORD-SHIPPED     VALUE 'S'.
      88 ORD-CANCELLED   VALUE 'C' 'X'.
   05 HTTP-CODE          PIC 9(3).
      88 HTTP-SUCCESS    VALUE 200 THRU 299.
      88 HTTP-CLIENT-ERR VALUE 400 THRU 499.
```

Calling `CSRD-ENUM-FR-CPY` on `"ORD-STATUS"` with `CSRD-CASE-SNAKE` (`3`):
- Strips common field prefixes when appropriate or transforms condition names according to `wire_case` (`ORD-PENDING` -> `"ord_pending"`, or `"pending"` when `88 PENDING`).
- Records both the underlying COBOL wire value (`'P'`, `'S'`, `'C'`) and `THRU` bounds (`200..299`, `400..499`) so `CSRD-ENUM-FLD-STR`, `CSRD-ENUM-STR-FLD`, and `CSRD-ENUM-VAL-FLD` work directly on raw COBOL Working-Storage bytes!

### 1.2 Imperative Builder (`CSRD-ENUM-NEW` + `CSRD-ENUM-ADD` + `CSRD-ENUM-ALIAS`)
When mapping external OpenAPI/Protobuf/SQL enums with explicit integer discriminants, aliases, or catch-all unknown handling:

```c
cobol_serde_enum_t *enm = NULL;
rc = cobol_serde_enum_new("PaymentState", 12, /*case_sensitive=*/0, &enm);
rc = cobol_serde_enum_add_variant(enm, "PAY-OPEN", 8, "open", 4, 1, /*other=*/0);
rc = cobol_serde_enum_add_alias(enm, 0, "PENDING", 7);
rc = cobol_serde_enum_add_alias(enm, 0, "O", 1);
rc = cobol_serde_enum_add_variant(enm, "PAY-SETTLED", 11, "settled", 7, 2, 0);
rc = cobol_serde_enum_add_variant(enm, "PAY-OTHER", 9, "unknown", 7, 99, /*other=*/1);
```

---

## 2. Wire Naming Case Styles (`cobol_serde_case_style_t`)

| Constant | COBOL Level-`88` | Input Identifier | Emitted Wire String |
| :--- | :--- | :--- | :--- |
| `COBOL_SERDE_CASE_PRESERVE` (`0`) | `CSRD-CASE-PRESERVE` | `ACCT-ACTIVE` | `"ACCT-ACTIVE"` |
| `COBOL_SERDE_CASE_CAMEL` (`1`) | `CSRD-CASE-CAMEL` | `ACCT-ACTIVE` | `"acctActive"` |
| `COBOL_SERDE_CASE_PASCAL` (`2`) | `CSRD-CASE-PASCAL` | `ACCT-ACTIVE` | `"AcctActive"` |
| `COBOL_SERDE_CASE_SNAKE` (`3`) | `CSRD-CASE-SNAKE` | `ACCT-ACTIVE` | `"acct_active"` |
| `COBOL_SERDE_CASE_SCREAMING_SNAKE` (`4`) | `CSRD-CASE-SCREAMING` | `ACCT-ACTIVE` | `"ACCT_ACTIVE"` |
| `COBOL_SERDE_CASE_KEBAB` (`5`) | `CSRD-CASE-KEBAB` | `ACCT-ACTIVE` | `"acct-active"` |
| `COBOL_SERDE_CASE_COBOL_HYPHEN` (`6`) | `CSRD-CASE-COBOL` | `acct_active` | `"ACCT-ACTIVE"` |

---

## 3. Aliases, Case Sensitivity & `@cdd(other)` Fallbacks

During deserialization (`cobol_serde_enum_from_str` / `CSRD-ENUM-FR-STR` and `cobol_serde_enum_field_from_str` / `CSRD-ENUM-STR-FLD`), candidate strings are matched in deterministic priority order:

1. **Canonical Wire String** (`wire_str`, exact or ASCII case-insensitive when `case_sensitive == 0`).
2. **Registered Deserialization Aliases** (`cobol_serde_enum_add_alias` / `CSRD-ENUM-ALIAS`, e.g. accepting `"OPEN"`, `"open"`, `"O"`, and `"PENDING"` while always serializing canonically as `"open"`).
3. **COBOL Condition Name** (`cobol_name`, e.g. `"PAY-OPEN"`).
4. **`@cdd(other)` Fallback Variant**: If a variant was registered with `is_other_fallback = 1` (`LS-OTHER = 1`), unrecognized wire inputs resolve cleanly to that fallback variant instead of failing, enabling forward-compatible REST clients when upstream servers add new enum values.
5. **Strict Rejection**: If no match and no `@cdd(other)` variant exists, returns `COBOL_SERDE_ERR_ENUM_UNKNOWN` (`22` / `CSRD-ERR-ENUM-UNKNOWN`).

---

## 4. Raw COBOL Wire Field Inspection, Hydration & Validation

Unlike C enums (which are always `int`), COBOL condition-bearing fields may be `PIC X(n)` (ASCII or `IBM037` EBCDIC), Zoned `PIC 9(n)`, binary `COMP`/`COMP-5`, or packed `COMP-3`:

- **`cobol_serde_enum_field_to_str` (`CSRD-ENUM-FLD-STR`)**: Unpacks `field_bytes` using `wire_opts` (including EBCDIC transcoding or `COMP-3` BCD unpacking), finds the matching level-`88` `VALUE` or `THRU` range, and writes the canonical wire string into `out_buf`.
- **`cobol_serde_enum_field_from_str` (`CSRD-ENUM-STR-FLD`)**: Resolves the wire string/alias to its target variant and packs the variant's primary COBOL `VALUE` literal directly into `out_field_bytes` in the caller's target codepage/numeric encoding.
- **`cobol_serde_enum_validate_field` (`CSRD-ENUM-VAL-FLD`)**: Verifies that `field_bytes` satisfies at least one level-`88` single value or `LOW THRU HIGH` inclusive range (`COBOL_SERDE_OK` if valid, `COBOL_SERDE_ERR_ENUM_UNKNOWN` if out-of-domain).

---

## 5. Enum Arrays <-> JSON String Arrays

Contiguous arrays of 32-bit enum discriminants (`PIC S9(9) COMP-5 OCCURS N TIMES`) convert directly to and from `JSONArray` handles of wire strings:

- **`cobol_serde_enum_arr_to_json` (`CSRD-ENUM-ARR-JSN`)**: Converts `count` integer discriminants into a new `cobol_serde_val_t` (`JSONArray` of strings, e.g. `["pending","shipped"]`).
- **`cobol_serde_enum_arr_from_json` (`CSRD-ENUM-JSN-ARR`)**: Parses a `JSONArray` of wire strings/aliases into `out_int_arr` (up to `max_items`, reporting actual count in `*out_count`, or `COBOL_SERDE_ERR_TRUNCATION` if `count > max_items`).
