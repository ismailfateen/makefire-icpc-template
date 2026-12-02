/**
 * Author: Simon Lindholm
 * Date: 2015-03-19
 * License: CC0
 * Source: me
 * Description: Template for manual 4x loop unrolling over i in [from, to): put
 *  the loop body in place of ... in F (F increments i). The first loop handles
 *  alignment to a multiple of 4, if needed.
 */
#pragma once

#define F {...; ++i;}
int i = from;
while (i&3 && i < to) F // for alignment, if needed
while (i + 4 <= to) { F F F F }
while (i < to) F
