/* DS Protect 1.10 encrypted-range markers.
 *
 * The library brackets the instructions it keeps encrypted with two hand-written sequences
 * (they pass pc to the range helpers and keep the range key inline, which C cannot express):
 * the opening one decrypts everything up to the matching key before running it, the closing one
 * encrypts it again. tools/dsprot_encode.py encrypts the ranges after compilation, as the
 * library's own build did, so nothing inside a range may need a relocation. */
#ifndef DSPROT_RANGES_H
#define DSPROT_RANGES_H

extern void Ov028_DSProt_Encryptor_StartRange(unsigned int *pRange);   /* Encryptor_StartRange */
extern void Ov028_DSProt_Encryptor_EndRange(unsigned int *pRange);   /* Encryptor_EndRange */

/* ARM-encoded range markers are DS-only; the PC port compiles the marked code normally. */
#define DSPROT_RANGE_BEGIN(key)
#define DSPROT_RANGE_END(key)

#endif
