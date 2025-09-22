/*
 * dtc.h
 *
 *  Created on: 2018/08/02
 *      Author: a0102067
 */

#ifndef DTC_H_
#define DTC_H_

#pragma bit_order left
#pragma unpack
struct dtc{
	unsigned short wk;
	union {
		unsigned char BYTE;
		struct {
			unsigned char CHNE:1;
			unsigned char CHNS:1;
			unsigned char DISEL:1;
			unsigned char DTS:1;
			unsigned char DM:2;
		} BIT;
	} MRB;
	union {
		unsigned char BYTE;
		struct {
			unsigned char MD:2;
			unsigned char SZ:2;
			unsigned char SM:2;
		} BIT;
	} MRA;
	void *SAR;
	void *DAR;
	unsigned short CRB;
	union {
		unsigned short WORD;
		struct {
			unsigned char CRAH;
			unsigned char CRAL;
		} BYTE;
	} CRA;
};

#endif /* DTC_H_ */
