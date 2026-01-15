// Furnace.h: interface for the CFurnace class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_FURNACE_H__30DA52C9_8D34_46E8_B7A5_7B30F43B1F53__INCLUDED_)
#define AFX_FURNACE_H__30DA52C9_8D34_46E8_B7A5_7B30F43B1F53__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
#include <iostream>
#include "math.h"
#include "string.h"
#include "MyList.h"
//#include "Stack.h"

class CFurnace  //算法内用到的炉子
{
public:
	CString Fur_type;         //炉子类型编号
	int WMAX;                 //最大承载量
	int No;                    //炉子序号
	int center;
	int type_num;              //炉子类型
	int lenth;                 //炉子内板卷的数量
	int coils_in[301];             //炉子内板卷在连表中的序号
	int start_time;            //炉子开始时间
	int finish_time;           //炉子完成时间
	float weight;              //炉子的重量
	float height;              //炉子的高度
	double cost;               //炉子的总费用
	double reducost;
	CList<COb,COb> ingot;
	CList<COb,COb> ingot_in_knap;  //背包问题中一定要放在炉子中的板卷
	int index;

public:
	CFurnace();
	virtual ~CFurnace();
	CFurnace & operator =(const CFurnace &r_fu);
	CFurnace::CFurnace(const CFurnace &theSource);
private:
};

#endif // !defined(AFX_FURNACE_H__30DA52C9_8D34_46E8_B7A5_7B30F43B1F53__INCLUDED_)
