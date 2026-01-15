// Para.h: interface for the Para class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_PARA_H__A5D1F543_6D46_4BE9_8996_E261C11BE143__INCLUDED_)
#define AFX_PARA_H__A5D1F543_6D46_4BE9_8996_E261C11BE143__INCLUDED_
#include "string.h"
#include "afxtempl.h"
#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
struct sttc_para			//静态参数结构体
	{
		int		m_data_a;//交货期"data" is wrong spelling,it should be "date"!
		int		m_data_b;
		int m_data_c;
		int m_data_d ;
		int m_data_e;
		int m_data_f ;

// 		int		m_date_a1;//交货期的6个时间参数
// 		int		m_date_a2;
// 		int		m_date_a3;
// 		int		m_date_a4;
// 		int		m_date_a5;
// 		int		m_date_a6;
		
		int m_MG_a;//材料组别/分选度 材料组别25
		int m_MG_b; //分选度4
		int m_MG_c; //材料组别2C
		int m_MG_d; //其它
		
		float		m_weight_leave;//剩余容量
		float		m_height_leave;//剩余高度惩罚
		
		int		m_hetong_a;//合同完整性  准发通过量惩罚
		int     m_hetong_a1;//准发通过量吨数
		int		m_hetong_b;  //工序欠量惩罚
		int		m_hetong_a2; //在库量吨数

		
		int		m_special_a;//特殊的 特殊出钢记号
		int		m_special_b;//特殊退火曲线
		int		m_special_c;//薄料
		int		m_special_d;//一般
		
		int		m_warehouse_a;//在库时间惩罚 下界
		int		m_warehouse_b;//在库时间惩罚 上界
		
		int		m_warehouse_a1;//板卷在库时间限制值 下界
		int		m_warehouse_a2;//板卷在库时间限制值 上界

		int		m_curve_a;//退火曲线 完全相同
		int		m_curve_b;//不同可混搭
		int		m_curve_c;//不同不可混搭

		int		m_dia_a;//外径
		int		m_dia_b;

		int		m_dia_a1;//外径的两个参数
		int		m_dia_a2;

		int		m_thickness_a;//厚度 相同
		int		m_thickness_b;//可混
		int		m_thickness_c;//不可混

	};
class Para  
{
public:
	Para();
	virtual ~Para();
	sttc_para mypara;
	CString DATA[31];
};

#endif // !defined(AFX_PARA_H__A5D1F543_6D46_4BE9_8996_E261C11BE143__INCLUDED_)
