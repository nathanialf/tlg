/* src/include/tlg_sce_gnm.h: the graphics library's imports the game calls,
 * named from their NIDs (config/imports.base.txt). The parameter names are
 * derived. */
#ifndef TLG_SCE_GNM_H
#define TLG_SCE_GNM_H

extern "C" {
int sceGnmUnmapComputeQueue(unsigned queue); /* FUN_01329890 */
/* writes a dispatch of the given thread groups into `dwords` words of a
 * command buffer; zero when it was written (FUN_01302150) */
int sceGnmDispatchDirect(unsigned *commands, unsigned dwords, unsigned groupsX, unsigned groupsY,
                         unsigned groupsZ, unsigned modifier);
/* writes an indirect dispatch, its groups read at the offset from the
 * arguments' base address, into `dwords` words of a command buffer; zero
 * when it was written. The one caller (FUN_01313d40) passes the cursor, 7,
 * its own second argument (a byte offset into the arguments' buffer) and
 * the shader's bits shifted by 3 with bit 0 of +0x47e8 */
int sceGnmDispatchIndirect(unsigned *commands, unsigned dwords, unsigned offset, unsigned modifier);
/* writes the compute queue's default state into a command buffer of the
 * given room; the words written (FUN_01302bb0) */
unsigned sceGnmDispatchInitDefaultHardwareState(unsigned *commands, unsigned long dwords);
/* writes the export shader's registers given, with the modifier, into
 * `dwords` words of a command buffer; zero when it was written
 * (FUN_0132bee0) */
int sceGnmSetEsShader(unsigned *commands, unsigned dwords, const unsigned *registers,
                      unsigned modifier);
/* the same for the compute shader (FUN_0132bd70, the modifier 0) */
int sceGnmSetCsShaderWithModifier(unsigned *commands, unsigned dwords, const unsigned *registers,
                                  unsigned modifier);
/* the same for the vertex shader with the modifier, and its update when
 * only the program's registers differ from the vertex shader set before
 * (FUN_0132b850) */
int sceGnmSetVsShader(unsigned *commands, unsigned dwords, const unsigned *registers,
                      unsigned modifier);
int sceGnmUpdateVsShader(unsigned *commands, unsigned dwords, const unsigned *registers,
                         unsigned modifier);
/* the same for the pixel shader, its registers given (null for none),
 * and its update when only the program's registers differ from the pixel
 * shader set before (FUN_0132bad0) */
int sceGnmSetPsShader350(unsigned *commands, unsigned dwords, const unsigned *registers);
int sceGnmUpdatePsShader350(unsigned *commands, unsigned dwords, const unsigned *registers);
/* tells the compute queue its ring has words up to the count given; the
 * one caller (FUN_0132a410) passes the queue's id from +0x8 and the ring's
 * write cursor less its start, a count of 32-bit words */
int sceGnmDingDong(unsigned queue, unsigned words);
}

#endif
