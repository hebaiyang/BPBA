// Ob.cpp: implementation of the COb class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
//#include "C4.h"
#include "Ob.h"
#include "math.h"
#include "Para.h"
//#include <inet.h>
#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

COb::COb()
{
	this->IsRest=false;
	m_bIsMark=FALSE;
	m_nStoveNum=0;
	m_nWidth=0;
	m_nThick=0;
	m_nOuter=0;
	m_nStuffGroup="";
	m_nSupplNum="";
	m_nWeight=0;
	m_strCurve="";
	m_strTrademark="";
	m_strCoilNum="";
	m_strDate="";
	m_strOutmark="";
	m_strDegree="";
	//m_strGroup="";
	m_strOrderNum="";
	m_nstate=0;
	//m_strQuality="";
	//m_strStatus="";
	m_strstate="";

	AdoptSign=FALSE;
	ThickSign=FALSE;
	UrgenSign=FALSE;
	PRI=0;
	PRINUM=0;
	widthsign=0;
	m_isSign[0]=false;
	m_isSign[1]=false;
	m_isSign[2]=false;
	m_isSign[3]=false;
	m_isSign[4]=false;
	m_isSign[5]=false;
	m_isLeave=false;
	m_isMix=false;
	Isused=false;
	IsYuliu=false;
	collect_num=0;
//	CC4App *C4=(CC4App *)AfxGetApp();
}

COb::~COb()
{
	int z=10;
}

COb & COb::operator =(const COb &r_ob)
{
	if(this==&r_ob)
		return *this;
	this->m_nOuter = r_ob.m_nOuter;
	this->m_nStuffGroup = r_ob.m_nStuffGroup;
	this->m_nSupplNum = r_ob.m_nSupplNum;
	this->m_nStoveNum = r_ob.m_nStoveNum;
	this->m_nWidth=r_ob.m_nWidth;
	this->m_nThick=r_ob.m_nThick;
	this->m_nWeight=r_ob.m_nWeight;
	this->m_strCurve=r_ob.m_strCurve;
	this->m_strTrademark=r_ob.m_strTrademark;
	this->m_strCoilNum=r_ob.m_strCoilNum;
	this->m_strDate=r_ob.m_strDate;
	this->m_strOutmark=r_ob.m_strOutmark;
	this->m_strDegree=r_ob.m_strDegree;
	this->ThickSign = r_ob.ThickSign;
	this->AdoptSign = r_ob.AdoptSign;
	this->PRI = r_ob.PRI;
	this->PRINUM=r_ob.PRINUM;
	this->widthsign=r_ob.widthsign;
	this->UrgenSign= r_ob.UrgenSign;
	//this->m_strGroup=r_ob.m_strGroup;
	this->m_strOrderNum=r_ob.m_strOrderNum;
	this->index=r_ob.index;
	this->m_nstate=r_ob.m_nstate;
	//this->m_strQuality-r_ob.m_strQuality;
	//this->m_strStatus=r_ob.m_strStatus;
	this->number1=r_ob.number1;
	this->number=r_ob.number;
	this->num=r_ob.num;
	this->m_strProductDate=r_ob.m_strProductDate;
	this->m_nPermitPass=r_ob.m_nPermitPass;
	this->m_nProcessLess=r_ob.m_nProcessLess;
	this->m_strDegrease=r_ob.m_strDegrease;
	this->m_strstate=r_ob.m_strstate;

	this->m_isSign[0]=r_ob.m_isSign[0];
	this->m_isSign[1]=r_ob.m_isSign[1];
	this->m_isSign[2]=r_ob.m_isSign[2];
	this->m_isSign[3]=r_ob.m_isSign[3];
	this->m_isSign[4]=r_ob.m_isSign[4];
	this->m_isSign[5]=r_ob.m_isSign[5];
	this->m_isLeave=r_ob.m_isLeave;
	this->m_isMix=r_ob.m_isMix;
	this->Isused=r_ob.Isused;
	this->IsYuliu=r_ob.IsYuliu;
	this->collect_num=r_ob.collect_num;
	this->weight_collect=r_ob.weight_collect;
	this->height=r_ob.height;
	for(int i=1;i<=this->collect_num;i++)
	{
		this->ingotlist[i]=r_ob.ingotlist[i];
	}
	return *this;
}

COb::COb(int num,int height)
{
	this->number=num;
	this->height=height;
}

COb::COb(const COb* pOb)
{
	this->m_nOuter=pOb->m_nOuter;
	this->m_nStuffGroup=pOb->m_nStuffGroup;
	this->m_nSupplNum=pOb->m_nSupplNum;
	this->m_nStoveNum=pOb->m_nStoveNum;
	this->m_nThick=pOb->m_nThick;
	this->m_nWidth=pOb->m_nWidth;
	this->m_nWeight=pOb->m_nWeight;
	this->m_strCurve=pOb->m_strCurve;
	this->m_strTrademark=pOb->m_strTrademark;
	this->m_strCoilNum=pOb->m_strCoilNum;
	this->m_strDate=pOb->m_strDate;
	this->m_strOutmark=pOb->m_strOutmark;
	this->m_strDegree=pOb->m_strDegree;
	//this->m_strGroup=pOb->m_strGroup;
	this->m_strOrderNum=pOb->m_strOrderNum;
	this->number1=pOb->number1;
	this->number=pOb->number;
	//this->m_strQuality=pOb->m_strQuality;
	//this->m_strStatus=pOb->m_strStatus;
	this->AdoptSign=pOb->AdoptSign;
	this->ThickSign=pOb->ThickSign;
	this->UrgenSign=pOb->UrgenSign;
	this->PRI=pOb->PRI;
	this->PRINUM=pOb->PRINUM;
	this->widthsign=pOb->widthsign;
	this->num=pOb->num;
	this->m_strProductDate=pOb->m_strProductDate;
	this->m_nPermitPass=pOb->m_nPermitPass;
	this->m_nProcessLess=pOb->m_nProcessLess;
	this->m_strDegrease=pOb->m_strDegrease;
	this->m_strstate=pOb->m_strstate;
	this->weight_collect=pOb->weight_collect;

	this->m_isSign[0]=pOb->m_isSign[0];
	this->m_isSign[1]=pOb->m_isSign[1];
	this->m_isSign[2]=pOb->m_isSign[2];
	this->m_isSign[3]=pOb->m_isSign[3];
	this->m_isSign[4]=pOb->m_isSign[4];
	this->m_isSign[5]=pOb->m_isSign[5];
	this->m_isLeave=pOb->m_isLeave;
	this->m_isMix=pOb->m_isMix;
	this->m_nstate=pOb->m_nstate;
	this->Isused=pOb->Isused;
	this->IsYuliu=pOb->IsYuliu;
	this->index=pOb->index;
	this->collect_num=pOb->collect_num;
	this->height=pOb->height;
	for(int i=1;i<=this->collect_num;i++)
	{
		this->ingotlist[i]=pOb->ingotlist[i];
	}
//	CC4App *C4=(CC4App *)AfxGetApp();
}

void COb::SetOuter(int outer)
{
	m_nOuter=outer;
	return;
}

void COb::SetStoveNum(int StoveNum)
{
	m_nStoveNum=StoveNum;
	return;
}

void COb::SetThick(float Thick)
{
	m_nThick=Thick;
	return;
}

void COb::SetWeight(float Weight)
{
	m_nWeight=Weight;
	return;
}

void COb::SetWidth(int Width)
{
	m_nWidth=Width;
	return;
}

void COb::SetCurve(CString Curve)
{
	m_strCurve=Curve;
	return;
}

void COb::SetTrademark(CString Trademark)
{
	m_strTrademark=Trademark;
	return;
}

void COb::SetCoilNum(CString CoilNum)
{
	m_strCoilNum=CoilNum;
	return;
}

void COb::SetDate(CString Date)
{
	m_strDate=Date;
	return;
}

void COb::SetOutmark(CString Outmark)
{
	m_strOutmark=Outmark;
	return;
}

void COb::SetDegree(CString Degree)
{
	m_strDegree=Degree;
	return;
}

/*void COb::SetGroup(CString Group)
{
	m_strGroup=Group;
	return;
}*/

void COb::SetOrderNum(CString OrderNum)
{
	m_strOrderNum=OrderNum;
	return;
}

/*void COb::SetStatus(CString Status)
{
	m_strStatus=Status;
	return;
}

void COb::SetQuality(CString Quality)
{
	m_strQuality=Quality;
	return;
}*/

void COb::SetStuffGroup(CString StuffGroup)
{
   m_nStuffGroup=StuffGroup;
	return;
}

void COb::SetSupplNum(CString SupplNum)
{
   m_nSupplNum=SupplNum;
	return;
}

void COb::Setnum(int number)
{
	num=number;
   return;

}

void COb::SetState(int state)
{
	m_nstate=state;
	return;

}

int COb::TimeDif(CString strTime1, CString strTime2)
{
	CString strYear = strTime1.Left(4);
	CString strMonth = strTime1.Mid(4,2);
	CString strDay = strTime1.Right(2);
	CTime time1(atoi(strYear),atoi(strMonth),atoi(strDay),0,0,0);
	
	strYear = strTime2.Left(4);
	strMonth = strTime2.Mid(4,2);
	strDay = strTime2.Right(2);
	CTime time2(atoi(strYear),atoi(strMonth),atoi(strDay),0,0,0);
	CTimeSpan Span = time1-time2;
	return Span.GetDays();

}

void COb::SetUrgenSign(int time)
{
	if(time<10 && time>6)
	{
		this->m_nstate=1;//紧急
	}
	else if(time>13&&time<=16)
	{
		this->m_nstate=0;//普通
	}
	else 
		this->m_nstate=-1;//脱期

}
void COb::SetPRI(int type,int dream)//1-表示按照所有优先级排，2-表示到月末时只按照交货期优先级排
{
//	CC4App *C4=(CC4App *)AfxGetApp();
	Para *C4=new Para();
	DATA=C4->DATA[dream];
	type=1;
	float obj=0;
	int num=0;
	int a[5];
	int b[5];
	int c[2][5];
	int minus;
	if (this->m_strCoilNum=="111770400")
	{
		int a=0;
	}
			/**这个地方加在库时间**/
	if (this->m_strProductDate=="00000000")
	{
		minus=0;
	}
	else
	{
		minus=this->TimeDif(this->m_strProductDate,DATA);
	}
	if(type==1||type==3)
	{
	   if((0-minus)>C4->mypara.m_warehouse_a1)
		{
		    num++;
		    a[4]=num;
		    b[4]=26;
		}
//	else {num++;a[7]=num;b[7]=C4->mypara.m_warehouse_b;}
		else
		{a[4]=1;b[4]=0;}
			/**这个地方加合同完整性**/
	    if (this->m_nPermitPass>=C4->mypara.m_hetong_a1)
		{
		    if (this->m_nWeight+C4->mypara.m_hetong_a2>=this->m_nProcessLess)
			{
			    num++;
			    a[3]=num;
			    b[3]=34;
			}
		    else
			{
			    num++;
		    	a[3]=num;
		    	b[3]=34;
			}
		}
	    else {a[3]=1;b[3]=0;}


	/**板卷厚度、特殊出钢记号、特殊退火曲线**/
		if (this->m_nThick<0.65||this->m_strCurve=="11"||this->m_strCurve=="12"||this->m_strCurve=="13"||this->m_strCurve=="34"||this->m_strCurve=="35"||this->m_strCurve=="36"||this->m_strCurve=="66"||this->m_strCurve=="67"||this->m_strCurve=="68"
			||this->m_strOutmark=="DQ0240D1"||this->m_strOutmark=="IP1240D1"||this->m_strOutmark=="DU3340D1"||this->m_strOutmark=="DT3480D1")
		{
			num++;
			a[2]=num;
			if (this->m_strOutmark=="DQ0240D1"||this->m_strOutmark=="IP1240D1"||this->m_strOutmark=="DU3340D1"||this->m_strOutmark=="DT3480D1")
				b[2]=27;
			if(this->m_strCurve=="11"||this->m_strCurve=="12"||this->m_strCurve=="13"||this->m_strCurve=="34"||this->m_strCurve=="35"||this->m_strCurve=="36"||this->m_strCurve=="66"||this->m_strCurve=="67"||this->m_strCurve=="68")
				b[2]=12;
			if(this->m_nThick<0.65)
				b[2]=45;
		}
		else {a[2]=1;b[2]=60;}

			/**板卷材料组别优先级、分选度**/
		if(this->m_nStuffGroup=="25"||this->m_nStuffGroup=="2C"||atoi(this->m_strDegree)==4)
		{
			num++;
			a[1]=num;
			if(this->m_nStuffGroup=="25")
				b[1]=34;
			else if(this->m_nStuffGroup=="2C")
				b[1]=32;
			else
				b[1]=33;
		}
		else {a[1]=1;b[1]=0;}
			int A=this->TimeDif(this->m_strDate,DATA);
		a[0]=++num;
		/*************出口合同**************/
//         if ((this->m_strOrderNum.Mid(1,1)>="a"&&this->m_strOrderNum.Mid(1,1)<="z")||(this->m_strOrderNum.Mid(1,1)>="A"&&this->m_strOrderNum.Mid(1,1)<="Z"))
        {
			if(A>5&&A<=10)          
			{
				if(this->m_nWeight+C4->mypara.m_hetong_a2<this->m_nProcessLess)
					b[0]=45;
				else
					b[0]=45;
			}
			else if(A>10)     b[0]=5;
			else if(A<=5)     
			{
				if(atoi(this->m_strDate.Mid(4,2))<atoi(DATA.Mid(4,2)))
					b[0]=26;//脱期但是跨月合同
				else if(this->m_nWeight+C4->mypara.m_hetong_a2<this->m_nProcessLess)
					b[0]=26;//脱期但如果赶过去仍不完整
				else        //脱期
					b[0]=26;
			}
			else                     b[0]=5;
		}
		int mini=b[0];
		int minidex=0;
// 		if((atoi(this->m_strDate.Mid(4,2))<=atoi(DATA.Mid(4,2)))||(0-minus)>C4.mypara.m_warehouse_a1)
// 		{
// 			for(int j=1;j<5;j++)
// 			{
// 				
// 				if(b[j]<mini&&(b[j]!=0))
// 				{
// 					mini=b[j];
// 					minidex=j;
// 				}
// 			}
// 		}
		
// 		c[0][0]=num;
// 		c[1][0]=mini;
// 		int n=1;
// 		for(int j=0;j<5;j++)
// 		{
// 			if(j!=minidex)
// 			{
// // 				c[0][n]=a[j];
// // 				c[1][n]=b[j];
// // 				n++;
// 				obj
// 			}
// 		}
// 		if(0-minus>5)
// 			obj=0;
// 		else
// 			obj+=c[1][0]*pow(0.835,c[0][0]-1)+c[1][1]*pow(0.835,c[0][1]-1)*0.01+c[1][2]*pow(0.835,c[0][2]-1)*0.01+c[1][3]*pow(0.835,c[0][3]-1)*0.01
// 			+c[1][4]*pow(0.835,c[0][4]-1)*0.01;
// 		if((this->m_strOutmark.Mid(0,6)=="AP0740"||this->m_strOutmark.Mid(0,6)=="AP1056")&&(this->m_strOrderNum.Mid(1,1)>="0"&&this->m_strOrderNum.Mid(1,1)<="9")
// 			&&(0-minus)<=4&&(this->m_nThick>=1.19)&&(obj>60)&&(this->m_nWidth<=1115))
// 			obj=68;
		obj=b[0]+0.8*b[1]+0.6*b[2]+0.4*b[3]+0.2*b[4];
	}
	if(type==2)
	{
		if(this->m_strDate.Mid(4,2)==DATA.Mid(4,2)||((0-minus)>5))
			obj=21;
		else
			obj=41;
	}
	if(type==3&&this->m_nStuffGroup=="25")
		obj=0;
	if(this->m_strDegree=="1")
		this->PRI=0;
	else
	    this->PRI=obj;
	delete C4;
}
void COb::SetThickSign()
{
	if(this->m_nThick>1.1)
	{
		this->ThickSign=TRUE;
	}
	else
		this->ThickSign=FALSE;
}

void COb::SetNumber1(int num)
{
	number1=num;
	return;

}
BOOL COb::IsLeave() const
{
	return m_isLeave;
}
BOOL COb::IsMix()const
{
	return m_isMix;
}
void COb::SetLeave(bool bl)
{
	m_isLeave=bl;
}
void COb::SetMix(bool bl)
{
	m_isMix=bl;
}

void COb::SetPRIR(int type)
{
//	CC4App *C4=(CC4App *)AfxGetApp();
	Para *C4=new Para();
	float obj=0;
	int num=0;
	int a[5];
	int b[5];
	int c[2][5];
			/**这个地方加在库时间**/
	int minus;
	if (this->m_strProductDate=="00000000")
	{
		minus=0;
	}
	else
	{
		minus=this->TimeDif(this->m_strProductDate,DATA);
	}
	if((0-minus)>C4->mypara.m_warehouse_a1)
	{
		num++;
		a[4]=num;
		b[4]=C4->mypara.m_warehouse_a;
	}
//	else {num++;a[4]=num;b[4]=C4->mypara.m_warehouse_b;}
	else{a[4]=1;b[4]=60;}
			/**这个地方加合同完整性**/
	if (this->m_nPermitPass>=C4->mypara.m_hetong_a1)
	{
		if (this->m_nWeight+C4->mypara.m_hetong_a2>=this->m_nProcessLess)
		{
			num++;
			a[3]=num;
			b[3]=C4->mypara.m_hetong_b;
		}
		else
		{
			num++;
			a[3]=num;
			b[3]=C4->mypara.m_hetong_a;
		}
	}
	else {a[3]=1;b[3]=60;}

	/**板卷厚度、特殊出钢记号、特殊退火曲线**/
			if (this->m_nThick<0.65||this->m_strCurve=="11"||this->m_strCurve=="12"||this->m_strCurve=="13"||this->m_strCurve=="34"||this->m_strCurve=="35"||this->m_strCurve=="36"||this->m_strCurve=="66"||this->m_strCurve=="67"||this->m_strCurve=="68"
				||this->m_strOutmark=="DQ0240D1"||this->m_strOutmark=="IP1240D1"||this->m_strOutmark=="DU3340D1"||this->m_strOutmark=="DT3480D1")
			{
				num++;
				a[2]=num;
				if (this->m_strOutmark=="DQ0240D1"||this->m_strOutmark=="IP1240D1"||this->m_strOutmark=="DU3340D1"||this->m_strOutmark=="DT3480D1")
					b[2]=C4->mypara.m_special_a;
				if(this->m_strCurve=="11"||this->m_strCurve=="12"||this->m_strCurve=="13"||this->m_strCurve=="34"||this->m_strCurve=="35"||this->m_strCurve=="36"||this->m_strCurve=="66"||this->m_strCurve=="67"||this->m_strCurve=="68")
					b[2]=C4->mypara.m_special_b;
				if(this->m_nThick<0.65)
					b[2]=C4->mypara.m_special_c;
			}
			else {a[2]=1;b[2]=60;}

			/**板卷材料组别优先级、分选度**/
			if(this->m_nStuffGroup=="25"||this->m_nStuffGroup=="2C"||atoi(this->m_strDegree)==4)
			{
				num++;
				a[1]=num;
				if(this->m_nStuffGroup=="25")
					b[1]=C4->mypara.m_MG_a;
				else if(this->m_nStuffGroup=="2C")
					b[1]=C4->mypara.m_MG_c;
				else
					b[1]=C4->mypara.m_MG_b;
			}
			else {a[1]=1;b[1]=60;}


			int A=this->TimeDif(this->m_strDate,DATA);
			a[0]=++num;
			/*************出口合同**************/
            if ((this->m_strOrderNum.Mid(1,1)>="a"&&this->m_strOrderNum.Mid(1,1)<="z")||(this->m_strOrderNum.Mid(1,1)>="A"&&this->m_strOrderNum.Mid(1,1)<="Z"))
            {
				if(A>13&&A<=17)          
				{
					if(this->m_nWeight+C4->mypara.m_hetong_a2>=this->m_nProcessLess)
						b[0]=15;
					else
                        b[0]=C4->mypara.m_data_a;
				}
				else if(A>17&&A<=20)     b[0]=C4->mypara.m_data_b;
				else if(A<=13)           
				{
					if(atoi(this->m_strDate.Mid(4,2))<atoi(DATA.Mid(4,2)))
						b[0]=5;
					else if(this->m_nWeight+C4->mypara.m_hetong_a2>=this->m_nProcessLess)
						b[0]=22;
					else
						b[0]=C4->mypara.m_data_c;
				}
				else if(A>20&&A<=23)     b[0]=C4->mypara.m_data_d;
				else                     b[0]=C4->mypara.m_data_f;
            }
			/**********其它合同*************/
            else
			{
				bool monthend=false; //判断是否是月末合同
				if(this->m_strDate.Mid(4,2)=="01"||this->m_strDate.Mid(4,2)=="03"||this->m_strDate.Mid(4,2)=="05"||this->m_strDate.Mid(4,2)=="07"||this->m_strDate.Mid(4,2)=="08"||this->m_strDate.Mid(4,2)=="10"||this->m_strDate.Mid(4,2)=="12")
				{
					if(this->m_strDate.Mid(6,2)=="31")
						monthend=true;
				}
				else
				{
					if(this->m_strDate.Mid(6,2)=="30")
						monthend=true;
				}
				if (monthend==true)//月合同
				{
					if(A>6&&A<=10)           
					{
						if(this->m_nWeight+C4->mypara.m_hetong_a2>=this->m_nProcessLess)
						b[0]=15;
					else
                        b[0]=C4->mypara.m_data_a;
					}
					else if(A>10&&A<=13)      b[0]=C4->mypara.m_data_b;
					else if(A<=6)             
					{
						if(atoi(this->m_strDate.Mid(4,2))<atoi(DATA.Mid(4,2)))
						    b[0]=5;
						else if(this->m_nWeight+C4->mypara.m_hetong_a2>=this->m_nProcessLess)
						    b[0]=19;
					    else
						    b[0]=C4->mypara.m_data_b;
					}
					else if(A>13&&A<=16)      b[0]=C4->mypara.m_data_d;
					else                      b[0]=C4->mypara.m_data_e;
				}
				else//按周交货合同
				{
					if(A>8&&A<=12)            
					{
						if(this->m_nWeight+C4->mypara.m_hetong_a2>=this->m_nProcessLess)
						b[0]=15;
					else
                        b[0]=C4->mypara.m_data_a;
					}
					else if(A>12&&A<=13)      b[0]=C4->mypara.m_data_b;
					else if(A<=8)             
					{
						if(this->m_nWeight+C4->mypara.m_hetong_a2>=this->m_nProcessLess)
						    b[0]=24;
						else
							b[0]=C4->mypara.m_data_c;
					}
					else if(A>13&&A<=16)      b[0]=C4->mypara.m_data_d;
					else                      b[0]=C4->mypara.m_data_f;
				}

			}
			int mini=b[0];
			int minidex=0;
			for(int j=1;j<5;j++)
			{
				
				if(b[j]<mini&&(b[j]!=0))
				{
					mini=b[j];
					minidex=j;
				}
			}
			c[0][0]=num;
			c[1][0]=mini;
			int n=1;
			for(int j=0;j<5;j++)
			{
				if(j!=minidex)
				{
					c[0][n]=a[j];
					c[1][n]=b[j];
					n++;
				}
			}
			obj+=c[1][0]*pow(0.835,c[0][0]-1)+c[1][1]*pow(0.835,c[0][1]-1)*0.01+c[1][2]*pow(0.835,c[0][2]-1)*0.01+c[1][3]*pow(0.835,c[0][3]-1)*0.01
				+c[1][4]*pow(0.835,c[0][4]-1)*0.01;
	if(this->IsRest==false&&type==1)   //非剩余板卷(前道工序)给惩罚,用于需求计划,相当于剩余板卷优先
		obj+=10;
	this->PRI=obj;
}

void COb::Is_Rest()
{
	this->IsRest=true;
}
bool COb::GetRest()
{
	return IsRest;
}
bool COb::CurveMatch(COb POb)
{
	bool cflag=false;
	if(this->m_strCurve==POb.m_strCurve)
		return true;
	else
	{
		int Curve=atoi(this->m_strCurve);
		switch(Curve) 
		{
		case 1:
		case 2:
		case 61:
		case 62:
			{
				if(atoi(POb.m_strCurve)==1||atoi(POb.m_strCurve)==2||atoi(POb.m_strCurve)==61||atoi(POb.m_strCurve)==62)
					cflag=true;
				break;
			}
		case 4:
		case 23:
		case 63:
		case 64:
			{
				if(atoi(POb.m_strCurve)==4||atoi(POb.m_strCurve)==23||atoi(POb.m_strCurve)==63||atoi(POb.m_strCurve)==64)
					cflag=true;
				break;
			}
		case 5:
		case 65:
			{
				if(atoi(POb.m_strCurve)==5||atoi(POb.m_strCurve)==65)
					cflag=true;
				break;
			}
		case 11:
		case 12:
		case 66:
		case 67:
			{
				if(atoi(POb.m_strCurve)==11|atoi(POb.m_strCurve)==12||atoi(POb.m_strCurve)==66||atoi(POb.m_strCurve)==67)
					cflag=true;
				break;
			}
		case 13:
		case 68:
			{
				if(atoi(POb.m_strCurve)==13||atoi(POb.m_strCurve)==68)
					cflag=true;
				break;
			}
		default:
			cflag=false;
		}
		return cflag;
	}
}

bool COb::ThickMatch(COb POb)
{
	if(this->m_nThick<1.1&&POb.m_nThick<1.1)
		return true;
	else if(this->m_nThick>=1.1&&POb.m_nThick>=1.1)
		return true;
	else
		return false;
}

bool COb::MixMatch(COb POb)
{
/*		int type=1;
	if(this->m_strCurve=="65"||atoi(this->m_strCurve)==5)//65和5号线板卷
		{
			//两卷65/5号线可以与一卷4号线的厚度大于1.1mm并且出钢记号的第三位小于等于1的混编。
			//退火曲线为05(65)的出钢记号不是DT3480D1的厚度大于1.5mm 板卷可以与出钢记号为DT3480D1的厚度小于1.1mm的板卷混编
			if((atoi(POb.m_strCurve)==5||POb.m_strCurve=="65")&&POb.m_strOutmark=="DT3480D1"&&POb.m_nThick<1.1)
			{
				if((this->m_strOutmark!="DT3480D1"&&this->m_nThick>1.5))
					return true;
			}
			//退火曲线为04(64)、出钢记号为AP0740且厚度大于0.9mm的板卷可以与曲线号为5(65)的厚度小于1.1mm且不是特殊出钢记号的板卷
			if(this->m_nThick<1.1)
			{
				int outm=atoi(POb.m_strOutmark.Mid(2,1));

					if(((atoi(POb.m_strCurve)==4||POb.m_strCurve=="64")&&(outm<1)&&POb.m_nThick>=0.9))
						return true;
			}
		}
		else if(atoi(this->m_strCurve)==4||this->m_strCurve=="64")//64和4号线板卷
		{
			//退火曲线为04（64）、出钢记号为AP0740且厚度大于0.9mm的板卷可以与曲线号为5（65）的厚度小于1.1mm且不是特殊出钢记号的板卷
			int outm=atoi(this->m_strOutmark.Mid(2,1));
			if((outm<1)&&this->m_nThick>=0.9)
			{
				if((atoi(POb.m_strCurve)==5||POb.m_strCurve=="65")&&POb.m_nThick<1.1)
				{
						return true;
				}
			}
			//板卷号为04（64）出钢记号为DQ0240的板卷可以和厚度大于等于2.0mm的出钢记号为AP0740D5的板卷混编
			else if(this->m_strOutmark=="DQ0240D1")
			{
				if(((atoi(POb.m_strCurve)==4||POb.m_strCurve=="64")&&POb.m_strOutmark=="AP0740D5"&&POb.m_nThick>2.0))
					return true;
			}
		}
		// 退火曲线为01（02）、合同号第二位不是字母且厚度大于0.65mm小于1.06mm的板卷可以与退火曲线为11（12）、13的出钢记号第三位小于2的薄料板卷混编
		else if((atoi(this->m_strCurve)==1||atoi(this->m_strCurve)==2)&&this->m_nThick>0.65&&this->m_nThick<1.06&&atoi(this->m_strOrderNum.Mid(1,1))>=0&&atoi(this->m_strOrderNum.Mid(1,1))<=9&&((this->m_nThick>0.696&&this->m_nThick<0.707)||(this->m_nThick>0.796&&this->m_nThick<0.808)||(this->m_nThick>0.896&&this->m_nThick<0.909)||(this->m_nThick>0.996&&this->m_nThick<1.01)))
		{
			if(((POb.m_strCurve=="11"||POb.m_strCurve=="12"||POb.m_strCurve=="13")&&atoi(POb.m_strOutmark.Mid(2,1))<2&&POb.m_nThick<1.1))
				return true;
		}
		//退火曲线为01（02）、合同号第二位不是字母且厚度大于0.65mm小于1.06mm的板卷可以与退火曲线为11（12）、13的出钢记号第三位小于2的薄料板卷混编
		else if((this->m_strCurve=="11"||this->m_strCurve=="12"||this->m_strCurve=="13")&&atoi(this->m_strOutmark.Mid(2,1))<2&&this->m_nThick<1.1)
		{
			if(((atoi(POb.m_strCurve)==1||atoi(POb.m_strCurve)==2)&&atoi(POb.m_strOrderNum.Mid(1,1))>=0&&atoi(POb.m_strOrderNum.Mid(1,1))<=9&&POb.m_nThick>0.65&&POb.m_nThick<1.06)&&((POb.m_nThick>0.696&&POb.m_nThick<0.707)||(POb.m_nThick>0.796&&POb.m_nThick<0.808)||(POb.m_nThick>0.896&&POb.m_nThick<0.909)||(POb.m_nThick>0.996&&POb.m_nThick<1.01)))
				return true;
		}*/
		return false;
}

void COb::SetProductDate(CString date)
{
	m_strProductDate=date;
	return;
}

void COb::SetProcessLess(int less)
{
	m_nProcessLess=less;
	return;
}

void COb::SetPermitPass(int pass)
{
	m_nPermitPass=pass;
}

void COb::SetDegrease(CString degrease)
{
	m_strDegrease=degrease;
	return;
}

void COb::SetState(CString state)
{
	m_strstate=state;
	return;
}


