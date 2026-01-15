// Stack.cpp: implementation of the CStack class.
//
//////////////////////////////////////////////////////////////////////

#include "stdafx.h"
#include "Stack.h"
#include "Ob.h"
//#include "C4.h"
#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CStack::CStack()
{
	m_nStoveNum=0;
	thickcost=0;         //厚度差异惩罚值
	ordercost=0;           //合同差异惩罚值
	difoucost=0;           //外径差异惩罚值
	curvecost=0;           //退火曲线惩罚值
	outercost=0;           //外径炉子搭配惩罚值
	datecost=0;            //交货期惩罚值
	Coil_Num=0;
	sym=FALSE;
	SWeight=0;
	SWidth=0;
	pri=0;
	isused=FALSE;
	thicksign=false;
	outersign=false;
	Coilnum=" ";
	mark=new CString[5];
	mark[0]="DQ0240D1";
	mark[1]="IP1240D1DU3340D1DT3140D1";
	mark[2]="DT3480D1DU3541D1";
//	CC4App *C4=(CC4App *)AfxGetApp();
	 ismix=false;
	 Swap_index="";
	 normal=false;
	 MiniPri=100;
}

CStack & CStack::operator =(const CStack &r_st)
{
	if(this==&r_st)
		return *this;
	for(int i=0;i<4;i++)
	{
		this->coil[i].operator = (r_st.coil[i]);
	}
	this->nIndex=r_st.nIndex;
	this->sym=r_st.sym;
	this->StUrSign=r_st.StUrSign;
	this->SWeight=r_st.SWeight;
	this->SWidth=r_st.SWidth;
	this->furnace=r_st.furnace;
	this->pri=r_st.pri;
	this->isused=r_st.isused;
	this->outersign=r_st.outersign;
	this->thicksign=r_st.thicksign;
	this->Coilnum=r_st.Coilnum;
	this->thickcost;         //厚度差异惩罚值
	this->ordercost;           //合同差异惩罚值
	this->difoucost;           //外径差异惩罚值
	this->curvecost;           //退火曲线惩罚值
	this->outercost;           //外径炉子搭配惩罚值
	this->datecost;            //交货期惩罚值
	this->Coil_Num=r_st.Coil_Num;
	this->m_nStoveNum=r_st.m_nStoveNum;
	this->Swap_index=r_st.Swap_index;
	this->normal=r_st.normal;
	this->ismix=r_st.ismix;
	this->MiniPri=r_st.MiniPri;
	return *this;
}


CStack::CStack(const CStack &theSource)
{
	for(int i=0;i<XN;i++)
	{
//		COb* POb1=new COb(&(theSource.coil[i]));
//		coil[i] = *POb1;
		if(theSource.coil[i].m_nOuter!=0)
		    coil[i] = theSource.coil[i];
	}
	StUrSign = theSource.StUrSign;
	SWeight = theSource.SWeight;
	SWidth = theSource.SWidth;
	sym = theSource.sym;
	furnace = theSource.furnace;
	pri=theSource.pri;
	isused=theSource.isused;
	thickcost = theSource.thickcost;
	ordercost = theSource.ordercost;
	difoucost = theSource.difoucost;
	curvecost = theSource.curvecost;
	outercost = theSource.outercost;
	nIndex=theSource.nIndex;
	datecost = theSource.datecost;
	Coil_Num = theSource.Coil_Num;
	Coilnum=theSource.Coilnum;
	mark=theSource.mark;
	outersign=theSource.outersign;
	m_nStoveNum=theSource.m_nStoveNum;
	mark=new CString[5];
	mark[0]="DQ0240D1";
	mark[1]="IP1240D1DU3340D1DT3140D1";
	mark[2]="DT3480D1DU3541D1";
//	CC4App *C4=(CC4App *)AfxGetApp();
	Swap_index=theSource.Swap_index;
	normal=theSource.normal;
	ismix=theSource.ismix;
	MiniPri=theSource.MiniPri;
}


void CStack::iniSet()
{
	for(int i=0;i<XN;i++)
	{
		coil[i].PRI=0;
		coil[i].m_nStoveNum=0;
		coil[i].m_nWidth=0;
		coil[i].m_nThick=0;
		coil[i].m_nOuter=0;
		coil[i].m_nWeight=0;
		coil[i].m_strCurve="";
		coil[i].m_strTrademark="";
		coil[i].m_strCoilNum="";
		coil[i].m_strDate="";
		coil[i].m_strOutmark="";
		coil[i].m_strDegree="";
		coil[i].m_strOrderNum="";
		coil[i].m_nStuffGroup="";
		coil[i].m_nSupplNum="";
		coil[i].UrgenSign=FALSE;
		coil[i].ThickSign=FALSE;
		coil[i].AdoptSign=FALSE;
	}
	furnace.Fur_type="";
	furnace.WMAX=0;
	StUrSign=FALSE;
	SWeight=0;
	SWidth=0;
	sym=0;
	thickcost = 0;
	ordercost = 0;
	difoucost = 0;
	curvecost = 0;
	outercost = 0;
	datecost = 0;
	Coil_Num = 0;
	pri=0;
	isused=FALSE;
}


CStack::~CStack()
{
	delete []mark;
}


void CStack::SetStUrSign()              //添加垛紧急标志函数
{
	for(int i=0;i<XN;i++)
	{
		while(coil[i].UrgenSign==true)
		{
			StUrSign=true;
			break;
		}
	}
}


float CStack::SumWeight()                 //垛总重函数
{
	SWeight=0;
	for(int i=0;i<XN;i++)
	{
		if(coil[i].m_nThick!=0)
		{
			SWeight+=coil[i].m_nWeight;
		}
	}
	return(SWeight);
}


int CStack::SumWidth()               //垛总宽度函数
{
	SWidth=0;
	int t=0;
	for(int i=0;i<XN;i++)
	{
		if(coil[i].m_nThick!=0)
		{
			t++;
			SWidth+=coil[i].m_nWidth;
		}
	}
	if(t==0)
		SWidth=0;
	else
		SWidth=SWidth+70*(t-1);
	return(SWidth);
}


int CStack::DateCost()                   //交货期惩罚函数
{
	int dCost=0;
	int difdue=0;
	for(int i=0;i<XN;i++)
	{
		if(coil[i].m_strCoilNum!="")
		{
			difdue=coil[i].TimeDif(coil[i].m_strDate,DATA);
			if(coil[i].m_strDegree=="4")
			{
				if(difdue<=9)
				{
					dCost+=3*difdue;
				}
				if(difdue>9&&difdue<=16)
				{
					dCost+=7*difdue;
				}
				if(difdue>16)
				{
					dCost+=17*difdue;
				}
			}
			else
			{
				if(difdue<=9)
				{
					dCost+=8*difdue;
				}
				if(difdue>9&&difdue<=16)
				{
					dCost+=13*difdue;
				}
				if(difdue>16)
				{
					dCost+=23*difdue;
				}
			}
		}
	}
	return(dCost);
}


int CStack::OuterCost()                            //外径惩罚函数
{
	int oCost=0;
	if((furnace.Fur_type=="BHH")||(furnace.Fur_type=="BNH"))
	{
		for(int i=0;i<XN;i++)
		{
			if(coil[i].m_nOuter>=2050)
			{
				oCost+=0;
			}
			if(coil[i].m_nOuter<2050&&coil[i].m_nOuter>=1950)
			{
				oCost+=2050-coil[i].m_nOuter;
			}
			if(coil[i].m_nOuter<1950)
			{
				if(i>=2)
				{
					oCost+=2050-coil[i].m_nOuter;
				}
				else
				{
					oCost+=60000;
				}
			}
		}
	}
	if((furnace.Fur_type=="HHS")||(furnace.Fur_type=="NHS"))
	{
		for(int i=0;i<XN;i++)
		{
			if(coil[i].m_nOuter>=2050)
			{
			   oCost+=60000;
			} 
		    else
			{
			   oCost+=0;
			}
		}
	}
	return(oCost);
}


bool CStack::CurveMatch(COb P,COb Q,int type,int k)               //退火曲线匹配函数（Q往P里匹配）
{
/*	bool s=false;
	bool flag23=false;
	bool flag5=false;
	int nIndex1 = atoi(P.m_strCurve);         //中心板卷
	int nIndex2 = atoi(Q.m_strCurve);         //要排进炉内的板卷
	int nIndex3;
	int Totalnum=0;
	if(k==5)
		nIndex3=0;
	else
	    nIndex3 = atoi(coil[k].m_strCurve);   //炉内用于交换的板卷
//	int ourmark2=atoi(P.m_strOutmark.Mid(2,1));
	int flag=0;
	int number=0;
	for(int i=0;i<XN;i++)
	{
		if(this->coil[i].m_nOuter!=0)
		{
			if(atoi(this->coil[i].m_strCurve)>40)
				number++;
			Totalnum++;
			if(atoi(this->coil[i].m_strCurve)==23)
				flag23=true;
			if(atoi(this->coil[i].m_strCurve)==5)
				flag5=true;
//			if(this->coil[i].m_nstate==1)
//				flag++;
		}
	}
	if((flag23&&atoi(Q.m_strCurve)==5)||(flag5&&atoi(Q.m_strCurve)==23))
		return false;
	if(type==2)
	{
		if(nIndex3>40)
			number--;
		if(nIndex2>40)
			number++;
	}
	else if(type==1)
	{
		if(nIndex2>40)
			number++;
	}
	if(nIndex1==nIndex2||(P.m_strDegree=="1"||Q.m_strDegree=="1"))
	{
		if(type==0)
			return true;
		else 
		{
			if(number>=2||number==0)
				return true;
			else return false;
		}
	}
		
	else
	{
		switch(nIndex1)
		{
		case 1:
		case 2:
			{
				if(type==0)   //最初选择可以搭配的板卷，条件可以放松
				{
					if((nIndex2==1)||(nIndex2==2)||(nIndex2==61)||(nIndex2==62)||(nIndex2==0))
						s=true;
					else
						s=false;
					break;
				}
				else         //正式组垛
				{
					if(number>=2)   //如果垛内HH板卷的数量大于等于2个，则装入相容的曲线号即可
					{
					    if((nIndex2==1)||(nIndex2==2)||(nIndex2==61)||(nIndex2==62)||(nIndex2==0))
					        s=true;
					    else 
						    s=false;
					}
				    else            //垛内的HH板卷数量小于2个
					{
					    if(Totalnum<=1)  //如果垛内的HH板卷的数量小雨2个且垛内板卷总数量小于等于1个，则说明只要下一个是HH就可以，这时只要装入相容的即可
						{
							if((nIndex2==1)||(nIndex2==2)||(nIndex2==61)||(nIndex2==62)||(nIndex2==0))
					            s=true;
							else
								s=false;
						}
						else if(number==0)  //如果垛内的总数量大于1个，且HH的板卷数量为零则必须转入NH的板卷
						{
							if((nIndex2==1)||(nIndex2==2)||(nIndex2==0))
								s=true;
							else
								s=false;
						}
					
					}
				    break;
				}
			}
		case 4:
		case 23:
			{
				if(type==0)
				{
					if((nIndex2==4)||(nIndex2==23)||(nIndex2==64)||(nIndex2==63)||(nIndex2==0))
						s=true;
					else
						s=false;
				}
				else
				{
					if(number>=2)
					{
						if((nIndex2==4)||(nIndex2==23)||(nIndex2==63)||(nIndex2==64)||(nIndex2==0))
					        s=true;
					    else 
						    s=false;
					}
					else
					{
						if(Totalnum<=1)
						{
							if((nIndex2==4)||(nIndex2==23)||(nIndex2==63)||(nIndex2==64)||(nIndex2==0))
					            s=true;
							else
								s=false;
						}
						else if(number==0)
						{
							if((nIndex2==4)||(nIndex2==23)||(nIndex2==0))
								s=true;
							else 
								s=false;
						}
						
					}
				}
				break;
			}
		case 5:
			{
				if(type==0)   //最初选择可以搭配的板卷，条件可以放松
				{
					if((nIndex2==5)||(nIndex2==65)||(nIndex2==0))
						s=true;
					else
						s=false;
					break;
				}
				else         //正式组垛
				{
					if(number>=2)   //如果垛内HH板卷的数量大于等于2个，则装入相容的曲线号即可
					{
						if((nIndex2==5)||(nIndex2==65)||(nIndex2==0))
							s=true;
						else 
							s=false;
					}
					else            //垛内的HH板卷数量小于2个
					{
						if(Totalnum<=1)  //如果垛内的HH板卷的数量小雨2个且垛内板卷总数量小于等于1个，则说明只要下一个是HH就可以，这时只要装入相容的即可
						{
							if((nIndex2==5)||(nIndex2==65)||(nIndex2==0))
								s=true;
							else
								s=false;
						}
						else if(number==0)  //如果垛内的总数量大于1个，且HH的板卷数量为零则必须转入NH的板卷
						{
							if((nIndex2==5)||(nIndex2==0))
								s=true;
							else
								s=false;
						}
						
					}
					break;
				}
			}
		case 11:
		case 12:
			{
				if(type==0)
				{
					if((nIndex2==11)||(nIndex2==12)||(nIndex2==66)||(nIndex2==67)||(nIndex2==0))
						s=true;
					else
						s=false;
				}
				else
				{
					if(number>=2)
					{
						if((nIndex2==11)||(nIndex2==12)||(nIndex2==66)||(nIndex2==67)||(nIndex2==0))
					        s=true;
					    else 
						    s=false;
					}
					else
					{
						if(Totalnum<=1)
						{
							if((nIndex2==11)||(nIndex2==12)||(nIndex2==66)||(nIndex2==67)||(nIndex2==0))
					            s=true;
							else
								s=false;
						}
						else if(number==0)
						{
							if((nIndex2==11)||(nIndex2==12)||(nIndex2==0))
								s=true;
							else 
								s=false;
						}
					
					}
				}
				break;
			}
		case 61:
		case 62:
			{
				if(type==0)  //最初选择可以搭配的板卷，条件可以放松
				{
					if((nIndex2==1)||(nIndex2==2)||(nIndex2==61)||(nIndex2==62)||(nIndex2==0))
						s=true;
					else
						s=false;
					break;
				}
				else       //正式组垛情况下
				{
					if(number>=2) //如果垛内HH板卷的数量大于等于2个，则装入相容的曲线号即可
					{
					    if((nIndex2==1)||(nIndex2==2)||(nIndex2==61)||(nIndex2==62)||(nIndex2==0))
					        s=true;
					    else 
						    s=false;
					}
				    else         //垛内HH板卷的数量小与2个
					{
					    if(Totalnum<=1) //总数量小于等于1时放入相容的板卷即可
						{
							if((nIndex2==1)||(nIndex2==2)||(nIndex2==61)||(nIndex2==62)||(nIndex2==0))
					            s=true;
							else
								s=false;
						}
						else           //总数量大于1且垛内HH板卷的数量小于2时，只能放入HH的板卷
						{
							if((nIndex2==61)||(nIndex2==62)||(nIndex2==0))
								s=true;
							else
								s=false;
						}
					}
				    break;
				}
			}
		case 63:
		case 64:
			{
				if(type==0)
				{
					if((nIndex2==4)||(nIndex2==23)||(nIndex2==64)||(nIndex2==63)||(nIndex2==0))
						s=true;
					else
						s=false;
				}
				else
				{
					if(number>=2)
					{
						if((nIndex2==4)||(nIndex2==23)||(nIndex2==63)||(nIndex2==64)||(nIndex2==0))
					        s=true;
					    else 
						    s=false;
					}
					else
					{
						if(Totalnum<=1)
						{
							if((nIndex2==4)||(nIndex2==23)||(nIndex2==63)||(nIndex2==64)||(nIndex2==0))
					            s=true;
							else
								s=false;
						}
						else
						{
							if((nIndex2==63)||(nIndex2==64)||(nIndex2==0))
								s=true;
							else 
								s=false;
						}
					}
				}
				break;
			}
		case 65:
			{
				if(type==0||Totalnum<=1)
				{
					if((nIndex2==65)||(nIndex2==5)||(nIndex2==0))
						s=true;
                    else
						s=false;
					break;
				}
				else
				{
					if(number>=2)
					{
					    if((nIndex2==65)||(nIndex2==5)||(nIndex2==0))
						    s=true;
					    else
						    s=false;
						break;
					}
				    else
					{
					    if(nIndex2==65||nIndex2==0)
						    s=true;
					    else
						    s=false;
						break;
					}
				}
			}
		case 66:
		case 67:
			{
				if(type==0||Totalnum<=1)
				{
					if((nIndex2==11)||(nIndex2==12)||(nIndex2==66)||(nIndex2==67)||(nIndex2==0))
						s=true;
					else
						s=false;
				}
				else
				{
					if(number>=2)
					{
						if((nIndex2==11)||(nIndex2==12)||(nIndex2==66)||(nIndex2==67)||(nIndex2==0))
					        s=true;
					    else 
						    s=false;
					}
					else
					{
						if(flag>0)
						{
							if((nIndex2==11)||(nIndex2==12)||(nIndex2==66)||(nIndex2==67)||(nIndex2==0))
					            s=true;
							else
								s=false;
						}
						else
						{
							if((nIndex2==66)||(nIndex2==67)||(nIndex2==0))
								s=true;
							else 
								s=false;
						}
					}
				}
				break;
			}
		case 68:
			{
				if(type==0||Totalnum<=1)
				{
					if((nIndex2==68)||(nIndex2==13)||(nIndex2==0))
						s=true;
					else
						s=false;
					break;
				}
				else
				{
				    if(number>=2)
					{
					    if((nIndex2==68)||(nIndex2==13)||(nIndex2==0))
						    s=true;
					    else
						    s=false;
						break;
					}
				    else
					{
					    if(nIndex2==68||nIndex2==0)
						    s=true;
					    else
						    s=false;
						break;
					}
				}
			}
		default: s=false;break;
			}
	return(s);
	}*/
    bool flag=P.CurveMatch(Q);
	return flag;
	
}


int CStack::CurveCost()           //退火曲线差异惩罚函数
{
	int cuCost=0;
	for(int i=0;i<XN-1;i++)
	{
		for(int j=i+1;j<XN;j++)
		{
			if(coil[j].m_strCurve=="")
				return cuCost;			
			else
			{
				if(coil[i].m_strCurve!=coil[j].m_strCurve)
				{
					cuCost+=0;
				}
			}
		}
	}	
		return(cuCost);
}


int CStack::OrderCost()                       //合同差异函数
{
	int coCost=0;
	for(int i=0;i<XN;i++)
	{
		for(int j=i+1;j<XN;j++)
		{
			if(coil[j].m_strOrderNum=="")
				return coCost;
			else
			{
				if(coil[i].m_strOrderNum!=coil[j].m_strOrderNum)
					coCost+=30;
			}
		}
	}
	return(coCost);
}


int CStack::DifOuCost()                       //外径差异函数
{
	int ouCost=0;
	if((furnace.Fur_type=="HHB")||(furnace.Fur_type=="NHB"))
	{
		for(int i=0;i<XN;i++)
		{
			if(coil[i].m_nOuter>2050)
			{
				for(int j=0;j<XN;j++)
				{
					for(int k=j+1;k<XN;k++)
					{
						ouCost+=abs(coil[i].m_nOuter-coil[i-1].m_nOuter);
					}
				}
			}
		}
	}
	return(ouCost);
}


float CStack::ThickCost()                    //厚度差异惩罚函数
{
	float tCost=0;
	for(int i=1;i<XN;i++)
	{
		if(coil[i].m_nThick!=0)
		{
			if(coil[i].ThickSign==coil[i-1].ThickSign)
			{
				tCost+=10*fabs(coil[i].m_nThick-coil[i-1].m_nThick);
			}
			else
				tCost+=60000;
		}
	}
	return(tCost);
}


double CStack::RestCapacity()                 //剩余容量函数
{
	float pz=0;
	pz=50*(furnace.WMAX-SumWeight());
	return(pz);
}


bool CStack::OuterMatch(COb *pob,int n)              //外径匹配函数
{
	int totalnum=0;
	int bnum=0;
	for(int i=0;i<XN;i++)
	{
		if(coil[i].m_nOuter>=2050&&(i!=n))
			bnum+=1;
		if(coil[i].m_nOuter!=0&&(i!=n))
			totalnum+=1;
	}
	if(totalnum==1&&bnum==1)
	{
/*		if(pob->m_nOuter>=coil[0].m_nOuter)
		{
			if(pob->m_nThick>=coil[0].m_nThick&&pob->m_nThick>0.65)
				return true;
			else
			{
				if(pob->m_nOuter-coil[0].m_nOuter<50&&coil[0].m_nThick>0.65)
					return true;
				else if(pob->m_nThick>0.65)
					return true;
				else 
					return false;
			}
		}
		if(pob->m_nOuter<coil[0].m_nOuter)
		{
			if((pob->m_nThick<=coil[0].m_nThick))
			{
				if(pob->m_nOuter>=1900&&coil[0].m_nThick>0.65)
				    return true;
				else 
					return false;
			}
			else
			{
				if(coil[0].m_nOuter-pob->m_nOuter<50&&pob->m_nThick>0.65)
				{
					return true;
				}
				else if(coil[0].m_nThick>0.65)
					return true;
				else
					return false;
			}
		}*/
		return true;
	}
	else if(totalnum==1&&bnum==0)
	{
/*		if(pob->m_nOuter>=coil[0].m_nOuter)
		{
			if(pob->m_nThick>=coil[0].m_nThick&&pob->m_nThick>0.65)
				return true;
			else
			{
				if(pob->m_nOuter-coil[0].m_nOuter<50&&coil[0].m_nThick>0.65)
					return true;
				else if(pob->m_nThick>0.65)
					return true;
				else 
					return false;
			}
		}
		if(pob->m_nOuter<coil[0].m_nOuter)
		{
			if((pob->m_nThick<=coil[0].m_nThick)&&(coil[0].m_nThick>0.65))
			{
				return true;
			}
			else
			{
				if(coil[0].m_nOuter-pob->m_nOuter<50&&pob->m_nThick>0.65)
				{
					return true;
				}
				else if(coil[0].m_nThick>0.65)//有问题
					return true;
				else
					return false;
			}
		}*/
		return true;
	}
	else if(totalnum>=2)
	{
		if((this->SumWidth()+pob->m_nWidth+70)>4690&&(this->SumWidth()+pob->m_nWidth+70)<4700)
			if(pob->m_nOuter>1850)
				return false;
		int k=0;
		for(int i=0;i<XN;i++)
		{
			if(coil[i].m_nOuter!=0)
			{
				if(coil[i].m_nOuter>=coil[k].m_nOuter&&(i!=n))
				{
				    if(coil[i].m_nOuter-coil[k].m_nOuter>50)
					    k=i;
				    else if(coil[i].m_nThick>=coil[k].m_nThick)
					    k=i;
				}
			    else if(coil[i].m_nOuter<coil[k].m_nOuter&&(i!=n))
				{
				    if((coil[k].m_nOuter-coil[i].m_nOuter<50)&&(coil[i].m_nThick>coil[k].m_nThick))
					    k=i;
				}
			}
		}
		if(coil[k].m_nOuter>pob->m_nOuter)
		{
			if(coil[k].m_nThick>=pob->m_nThick&&coil[k].m_nThick>0.65)
				return true;
			else if(coil[k].m_nThick<=pob->m_nThick&&coil[k].m_nOuter-pob->m_nOuter<50&&pob->m_nThick>0.65)
				return true;
			else if(coil[k].m_nThick<=pob->m_nOuter&&coil[k].m_nThick>0.65)
				return true;
			else 
				return false;
		}
		else if(coil[k].m_nOuter<=pob->m_nOuter)
		{
			if(coil[k].m_nThick<=pob->m_nThick&&pob->m_nThick>0.65)
				return true;
			else if(coil[k].m_nThick>=pob->m_nThick&&pob->m_nOuter-coil[k].m_nOuter<50&&coil[k].m_nThick>0.65)
				return true;
			else if(coil[k].m_nThick>=pob->m_nThick&&pob->m_nThick>0.65)
				return true;
			else 
				return false;
		}
	}
}


bool CStack::ThickMatch(COb *pob,int sw)//厚度匹配函数sw=6,表示寻找搭配数据，sw=5表示正式编排，sw=k主要用于交换
{
/*	CStack ts;
	int pn[3];
	int num=0;
	if(sw==5)
	{
		for(int k=0;k<XN;k++)
		{
		    if(this->coil[k].m_nOuter!=0)
			{
			    ts.coil[num]=this->coil[k];//my
			    num++;
			
			}
		}
	    ts.coil[num]=pob;//my

	}
	
	if((coil[0].ThickSign != pob->ThickSign))
	{
		if(CheckOutMark(coil[0].m_strOutmark,coil[0])==2&&CheckOutMark(pob->m_strOutmark,pob)==2&&(pob->m_strOutmark.Mid(0,4)=="DT01"&&pob->m_nThick>1.5&&coil[0].m_strOutmark.Mid(0,4)!="DT01"))
			return true;
		//不是高强钢考虑厚度
		if(atoi(coil[0].m_strOutmark.Mid(2,1))<=2||atoi(pob->m_strOutmark.Mid(2,1))<=2)
		    return false;
		//68号线除DU3340D1、IP1240D1、DT3140D1外考虑厚度
		else if(coil[0].m_strCurve=="68"&&pob->m_strCurve=="68"&&(coil[0].m_strOutmark=="DU3340D1"||coil[0].m_strOutmark=="IP1240D1"||coil[0].m_strOutmark=="DT3140D1")&&(pob->m_strOutmark=="DU3340D1"||pob->m_strOutmark=="IP1240D1"||pob->m_strOutmark=="DT3140D1"))
			return false;
		//不是33、34、35、36号线的考虑厚度
		else if(!(coil[0].m_strCurve=="33"||coil[0].m_strCurve=="34"||coil[0].m_strCurve=="35"||coil[0].m_strCurve=="36"))
			return false;
		
	}
	
	else
	{
		if(coil[0].ThickSign)//同为厚
			return true;
		else if(num<=1||sw==6)
			return true;
		else                 //同为薄
		{
 			ts.SetOrder(); //my
 			if((num==2&&ts.coil[1].m_nThick<0.45)||(num==3&&ts.coil[1].m_nThick<0.65)||(num==3&&ts.coil[2].m_nThick<0.45))//my
 				return false;//my
			float mini=0;
			float outer=0;
			for(int i=0;i<XN;i++)
			{
				if(i!=sw)
				{
					mini=coil[i].m_nThick;
					outer=coil[i].m_nOuter;
					break;
				}
			}
			for(i=0;i<XN;i++)
			{
				if(coil[i].m_nOuter!=0)
				{
					if(((outer-coil[i].m_nOuter<50&&outer-coil[i].m_nOuter>0&&coil[i].m_nThick>mini)||coil[i].m_nOuter-outer>50)&&i!=sw)
					{
						mini=coil[i].m_nThick;
						outer=coil[i].m_nOuter;
					}
				}
			}
			if((outer-pob->m_nOuter<50&&outer-pob->m_nOuter>0&&pob->m_nThick>mini)||pob->m_nOuter-outer>50)
				mini=pob->m_nThick;
			if(mini<=0.65)
				return false;
			else 
				return true;
		}
	}*/
	bool flag;
	if(this->coil[0].m_nOuter!=0)
		flag=this->coil[0].ThickMatch(pob);
	else
		flag=true;
	return flag;
}


float CStack::vZ(COb *pob)
{	
	int vc1=0;
	float vc2=0;
	float vZ=0;
	float vfx=0;
	float vpz=0;
	vfx = 5*pob->m_nWeight;
	vpz = 5*pob->m_nWeight;
	vc1 = DateCost() + OuterCost();
	vc2 = CurveCost() + OrderCost() + DifOuCost() + ThickCost();
	vZ = vfx + vpz + vc1 + vc2;
	return (vZ);
}



void CStack::SetOrder()
{
/*	int k=0;
	COb temp;  
	for(int j=0;j<XN;j++)
	{
		k=j;
		for(int i=j;i<XN;i++)
		{
			if(coil[i].m_nOuter!=0)
			{
				if(coil[i].m_nOuter>coil[j].m_nOuter)
				{
					if(abs(coil[i].m_nOuter-coil[j].m_nOuter)<50)
					{
						if(coil[i].m_nThick>coil[j].m_nThick)
						{
							k=i;
							temp=coil[k];
							coil[k]=coil[j];
							coil[j]=temp;						
						}
						else if(coil[i].m_nThick==coil[j].m_nThick)
						{
							k=i;
							temp=coil[k];
							coil[k]=coil[j];
							coil[j]=temp;
						}
						else
							continue;
					}
					else
					{
						k=i;
						temp=coil[k];
						coil[k]=coil[j];
						coil[j]=temp;					
					}
				}
			}
		}
	}*/
	int k=0;
	COb temp;  
	for(int j=0;j<XN;j++)
	{
		k=j;
		if(coil[j].m_nOuter>=2050)   //设置外径标志为
			this->outersign=true;
		for(int i=j;i<XN;i++)
		{
			if(coil[i].m_nOuter!=0)
			{
				if(coil[i].m_nOuter>coil[j].m_nOuter)
				{
					if(coil[i].m_nOuter-coil[j].m_nOuter>50)
					{
						k=i;
						temp=coil[k];
						coil[k]=coil[j];
						coil[j]=temp;
					}
					else
					{
						if(coil[i].m_nThick>coil[j].m_nThick)
						{
							k=i;
						    temp=coil[k];
						    coil[k]=coil[j];
						    coil[j]=temp;
						}
					}
				}
				else if(coil[i].m_nOuter<coil[j].m_nOuter)
				{
					if(coil[j].m_nOuter-coil[i].m_nOuter<50)
					{
						if(coil[i].m_nThick>coil[j].m_nThick)
						{
							k=i;
						    temp=coil[k];
						    coil[k]=coil[j];
						    coil[j]=temp;
						}
					}
				}
			}
		}
	}

}

bool CStack::FixMatch(COb *pob)//?????
{
	if((pob->m_strCurve=="04") && (pob->m_nThick>1.2))
	{
		int ourmark1=atoi(pob->m_strOutmark.Mid(2,1));
		if(ourmark1<=1)
		{
			if(this->coil[0].m_strCurve=="65"||this->coil[0].m_strCurve=="05")
			{
				if(this->coil[1].m_nOuter!=0)
				{
				    if(this->coil[1].m_strCurve=="65"||this->coil[1].m_strCurve=="05")
					{
						if(!pob->AdoptSign)
					        return true;
				        else
					        return false;
					}
				}
			}
			else
				return false;
		}
		else
			return false;
	}
	else if(pob->m_strOutmark=="DT3480D1"&&pob->m_nThick<1.1)
	{
		if(this->coil[0].m_strOutmark!="DT3480D1"&&pob->m_nThick>1.2)
		{
			if(!pob->AdoptSign)
			    return true;
			else
			    return false;
		}

	}
	else if(pob->m_strCurve=="11"||pob->m_strCurve=="12")
	{
		int outm=atoi(pob->m_strOutmark.Mid(2,1));
		int ordern=atoi(this->coil[0].m_strOrderNum.Mid(1,1));
		if(ordern<=9&&ordern>=0&&this->coil[0].m_nThick>0.65&&this->coil[0].m_nThick<1.0)
		{
			return true;
		}
		else
			return false;
	}
	else 
	    return false;
}

int CStack::SetStackNum()          //统计垛内板卷数函数
{
	int t=0;
	for(int i=0;i<XN;i++)
	{
		if(coil[i].m_nOuter!=0)
			t+=1;
	}
	return(t);
}

BOOL CStack::CheckUrgen()
{
	BOOL C;
	C=FALSE;
    {
		for(int i=0;i<XN;i++)
		{
			if(coil[i].m_nOuter!=0)
			{
				coil[i].SetUrgenSign(coil[i].TimeDif(coil[i].m_strDate,DATA));
		        if(coil[i].m_nstate==1)
				{
				    C=TRUE;
				    break;
				}
			}
		}
	    return(C);
	}

}

int CStack::GetUrgenNum()
{
	int a;
	a=0;
	for(int i=0;i<XN;i++)
	{
	    if(coil[i].m_nOuter!=0)
		{
		    coil[i].SetUrgenSign(coil[i].TimeDif(coil[i].m_strDate,DATA));
		    if(coil[i].m_nstate==1)
			{
				    a++;
			}
		}
	}
    return(a);

}

BOOL CStack::CheckNH()
{
	BOOL a;
	a=FALSE;
	int aa = 0;
	if(coil[0].m_nOuter!=0)
	{
        aa = atoi(coil[0].m_strCurve);
	}
	for(int i=0;i<(XN-1);i++)
	{		
		if(coil[i+1].m_nOuter!=0)
		{		
            int bb=atoi(coil[i+1].m_strCurve);
			if(atoi(coil[i+1].m_strCurve)>aa)
			{
			    aa=atoi(coil[i+1].m_strCurve);
			}
		}	
	}
	if(aa==1||aa==2||aa==4||aa==5||aa==11||aa==12||aa==13||aa==23||aa==33||aa==34||aa==35)
	{
		a=TRUE;
	}
	else
	{
		a=FALSE;
	}
    return(a);


}

BOOL CStack::CheckHH()
{
	BOOL a;
	a=FALSE;
	int aa = 0;
	if(coil[0].m_nOuter!=0)
	{
        aa = atoi(coil[0].m_strCurve);
	}
	for(int i=0;i<(XN-1);i++)
	{		
		if(coil[i+1].m_nOuter!=0)
		{		
            int bb=atoi(coil[i+1].m_strCurve);
			if(atoi(coil[i+1].m_strCurve)>aa)
			{
			    aa=atoi(coil[i+1].m_strCurve);
			}
		}	
	}
	if(aa==61||aa==62||aa==63||aa==64||aa==65||aa==66||aa==67||aa==68)
	{
		a=TRUE;
	}
	else
	{
		a=FALSE;
	}
    return(a);

}

BOOL CStack::CheckOurer()
{
	BOOL a;
	a=FALSE;
	for(int i=0;i<3;i++)
	{		
		if(coil[i].m_nOuter!=0)
		{		
            
			if(coil[i].m_nOuter>2050)
			{
			    a=TRUE;	
			}
		}	
	}
    return(a);


}

bool CStack::Specmark(COb P, COb Q)
{
	bool flag=false;             //用来记录是否聚类中心有特殊出钢记号
// 	for(int i=0;i<5;i++)
// 	{
// 		if(this->coil[0].m_strOutmark==mark[i])
// 		{
// 			flag=true;
// 			break;
// 		}
// 	}
	if(CheckOutMark(this->coil[0].m_strOutmark,this->coil[0])!=37)
		flag=true;
	if(flag==true)                  //如果聚类中心有特殊出钢记号，那么判断是否将要放入的板卷具有相同的出钢记号
	{
//		for(i=0;i<5;i++)
//		{
			if(CheckOutMark(Q.m_strOutmark,Q)==CheckOutMark(this->coil[0].m_strOutmark,this->coil[0]))
			{
				return true;
			}
			else if(Q.m_strDegree=="1")
				return true;
			else
				return false;
//		}
//		return false;
	}
	else if(flag==false)
	{
		if(CheckOutMark(Q.m_strOutmark,Q)==37)
		    return true;
		else
			return false;
	}
}



bool CStack::MixMatch(COb Coil,int type)
{
/*	bool flag23=false;
	bool flag5=false;

	bool flags=false;
	bool flagc=false;
	int HHnum=0;
	int Total=0;
	float mini=0;//最下面板卷的厚度
	float outer=0;//最下面板卷的外景
	CStack ts;
	if(this->coil[0].IsMix()==true||Coil.IsMix()==true)
		return false;
	for(int i=0;i<XN;i++)
	{
		if(coil[i].m_nOuter!=0)
		{
//			ts.coil[i]=coil[i];//my
			if(((outer-coil[i].m_nOuter<50&&outer-coil[i].m_nOuter>0&&coil[i].m_nThick>mini)||coil[i].m_nOuter-outer>50))
			{
				mini=coil[i].m_nThick;
				outer=coil[i].m_nOuter;
			}
			if(this->coil[i].IsMix()==true)
				return false;
			if(atoi(this->coil[i].m_strCurve)==23)
				flag23=true;
			if(atoi(this->coil[i].m_strCurve)==5)
				flag5=true;
		}
	}
//	ts.coil[i]=&Coil;//my
	if(type==1)
	{
		int num=0;
		for(i=0;i<XN;i++)
		{
			if(coil[i].m_nOuter!=0)
			{
				ts.coil[i]=coil[i];
				num++;
			}
		}
		ts.coil[num]=&Coil;
	}
	ts.SetOrder();
	if((outer-Coil.m_nOuter<50&&outer-Coil.m_nOuter>0&&Coil.m_nThick>mini)||Coil.m_nOuter-outer>50)
		mini=Coil.m_nThick;
	for(i=0;i<XN;i++)
	{
		if(this->coil[i].m_nOuter!=0)
		{
			Total++;
			if(atoi(this->coil[i].m_strCurve)>40)
				HHnum++;
		}
	}
	/******************后加入的05与04混搭时也以05为主****************************/
/*	if(HHnum==0)
	{
		if(atoi(coil[0].m_strCurve)==4&&atoi(Coil.m_strCurve)==5)
			HHnum++;
		else if(atoi(coil[0].m_strCurve)==5&&atoi(Coil.m_strCurve)==4)
		{
			for (i=0;i<XN;i++)
			{
				if (atoi(coil[i].m_strCurve)==5&&coil[i].m_nOuter!=0)
				{
					HHnum++;
				}
			}
		}
		else if (atoi(coil[0].m_strCurve)==4&&Coil.m_strCurve!="65")
		{
			for (i=0;i<XN;i++)
			{
				if (atoi(coil[i].m_strCurve)==5&&coil[i].m_nOuter!=0)
				{
					HHnum++;
				}
			}
		}
	}
	if(atoi(Coil.m_strCurve)>40)
		HHnum++;
// 	for(i=0;i<5;i++)
// 	{
// 		if(this->coil[0].m_strOutmark==mark[i])
// 		{
// 			flags=true;
// 			break;
// 		}
// 	}
	if(CheckOutMark(this->coil[0].m_strOutmark,this->coil[0])!=37)
		flags=true;
// 	for(i=0;i<5;i++)
// 	{
// 		if(Coil.m_strOutmark==mark[i])
// 		{
// 			flagc=true;
// 			break;
// 		}
// 	}
	if(CheckOutMark(Coil.m_strOutmark,Coil)!=37)
		flagc=true;
	if(type==0)
	{
		if(this->coil[0].m_strCurve=="65"||atoi(this->coil[0].m_strCurve)==5)//65和5号线板卷
		{
			//两卷65/5号线可以与一卷4号线的厚度大于1.1mm并且出钢记号的第三位小于等于1的混编。
// 			if(atoi(Coil.m_strCurve)==4&&Coil.m_nThick>1.1)
// 			{
// 				int outm=atoi(Coil.m_strOutmark.Mid(2,1));
// 				if((outm<1)&&((Total<=1)||(HHnum>=2)||(HHnum==0)))
// 					return true;
// 			}
			//退火曲线为05(65)的出钢记号不是DT3480D1的厚度大于1.5mm 板卷可以与出钢记号为DT3480D1的厚度小于1.1mm的板卷混编
			if((atoi(Coil.m_strCurve)==5||Coil.m_strCurve=="65")&&Coil.m_strOutmark=="DT3480D1"&&Coil.m_nThick<1.1)
			{
				if((this->coil[0].m_strOutmark!="DT3480D1"&&this->coil[0].m_nThick>1.5)&&((Total<=1)||(HHnum>=2)||(HHnum==0)))
					return true;
			}
			//退火曲线为04(64)、出钢记号为AP0740且厚度大于0.9mm的板卷可以与曲线号为5(65)的厚度小于1.1mm且不是特殊出钢记号的板卷
			if(this->coil[0].m_nThick<1.1)
			{
				int outm=atoi(Coil.m_strOutmark.Mid(2,1));
				if(flags==false&&!flag23)
				{
					if(((atoi(Coil.m_strCurve)==4||Coil.m_strCurve=="64")&&(outm<1)&&Coil.m_nThick>=0.9)&&((Total<=1)||(HHnum>=2)||(HHnum==0)))
						return true;
				}
			}
		}
		else if(atoi(this->coil[0].m_strCurve)==4||this->coil[0].m_strCurve=="64")//64和4号线板卷
		{
			//退火曲线为04（64）、出钢记号为AP0740且厚度大于0.9mm的板卷可以与曲线号为5（65）的厚度小于1.1mm且不是特殊出钢记号的板卷
			int outm=atoi(this->coil[0].m_strOutmark.Mid(2,1));
			if((outm<1)&&this->coil[0].m_nThick>=0.9&&!flag23)
			{
				if((atoi(Coil.m_strCurve)==5||Coil.m_strCurve=="65")&&Coil.m_nThick<1.1)
				{
					if((flagc==false)&&((Total<=1)||(HHnum>=2)||(HHnum==0)))
						return true;
				}
			}
			//板卷号为04（64）出钢记号为DQ0240的板卷可以和厚度大于等于2.0mm的出钢记号为AP0740D5的板卷混编
			else if(this->coil[0].m_strOutmark=="DQ0240D1")
			{
				if(((atoi(Coil.m_strCurve)==4||Coil.m_strCurve=="64")&&Coil.m_strOutmark=="AP0740D5"&&Coil.m_nThick>2.0)&&((Total<=1)||(HHnum>=2)||(HHnum==0)))
					return true;
			}
		}
		// 退火曲线为01（02）、合同号第二位不是字母且厚度大于0.65mm小于1.06mm的板卷可以与退火曲线为11（12）、13的出钢记号第三位小于2的薄料板卷混编
		else if((atoi(this->coil[0].m_strCurve)==1||atoi(this->coil[0].m_strCurve)==2)&&this->coil[0].m_nThick>0.65&&this->coil[0].m_nThick<1.06&&atoi(this->coil[0].m_strOrderNum.Mid(1,1))>=0&&atoi(this->coil[0].m_strOrderNum.Mid(1,1))<=9&&((this->coil[0].m_nThick>0.696&&this->coil[0].m_nThick<0.707)||(this->coil[0].m_nThick>0.796&&this->coil[0].m_nThick<0.808)||(this->coil[0].m_nThick>0.896&&this->coil[0].m_nThick<0.909)||(this->coil[0].m_nThick>0.996&&this->coil[0].m_nThick<1.01)))
		{
			if(((Coil.m_strCurve=="11"||Coil.m_strCurve=="12"||Coil.m_strCurve=="13")&&atoi(Coil.m_strOutmark.Mid(2,1))<2&&Coil.m_nThick<1.1)&&((Total<=1)||(HHnum>=2)||(HHnum==0)))
				return true;
		}
		//退火曲线为01（02）、合同号第二位不是字母且厚度大于0.65mm小于1.06mm的板卷可以与退火曲线为11（12）、13的出钢记号第三位小于2的薄料板卷混编
		else if((this->coil[0].m_strCurve=="11"||this->coil[0].m_strCurve=="12"||this->coil[0].m_strCurve=="13")&&atoi(this->coil[0].m_strOutmark.Mid(2,1))<2&&this->coil[0].m_nThick<1.1)
		{
			if(((atoi(Coil.m_strCurve)==1||atoi(Coil.m_strCurve)==2)&&atoi(Coil.m_strOrderNum.Mid(1,1))>=0&&atoi(Coil.m_strOrderNum.Mid(1,1))<=9&&Coil.m_nThick>0.65&&Coil.m_nThick<1.06)&&((Total<=1)||(HHnum>=2)||(HHnum==0))&&((Coil.m_nThick>0.696&&Coil.m_nThick<0.707)||(Coil.m_nThick>0.796&&Coil.m_nThick<0.808)||(Coil.m_nThick>0.896&&Coil.m_nThick<0.909)||(Coil.m_nThick>0.996&&Coil.m_nThick<1.01)))
				return true;
		}
		return false;
	}
	else if(type==1)
	{
		if(this->coil[0].m_strCurve=="65"||atoi(this->coil[0].m_strCurve)==5)
		{
			//这个地方有争议，是否要求65/5号板卷的厚度小于1.1
// 			if(this->coil[1].m_nOuter!=0&&(this->coil[0].m_strCurve=="65"||atoi(this->coil[0].m_strCurve)==5)&&this->coil[0].m_nThick<1.1)
// 			{
// 				if((atoi(Coil.m_strCurve)==4&&Coil.m_nThick>1.1&&atoi(Coil.m_strOutmark.Mid(2,1))<1)&&((Total<=1)||(HHnum>=2)||(HHnum==0))&&(Total<=1||mini>0.65))
// 					return true;
// 			}
			if(this->coil[0].m_nThick<1.1&&flags==false&&!flag23)
			{
                int outm=atoi(Coil.m_strOutmark.Mid(2,1));
				if(((atoi(Coil.m_strCurve)==4||Coil.m_strCurve=="64")&&(outm<1)&&Coil.m_nThick>=0.9)&&((Total<=1)||(HHnum>=2)||(HHnum==0))&&(Total<=1||(Total==2&&ts.coil[1].m_nThick>0.45&&mini>0.65)||(Total==3&&ts.coil[1].m_nThick>0.65&&ts.coil[2].m_nThick>0.45&&mini>0.65)))
					return true;
			}
			if(this->coil[0].m_strOutmark!="DT3480D1"&&this->coil[0].m_nThick>1.5)
			{
				if((Coil.m_strOutmark=="DT3480D1"&&Coil.m_nThick<1.1)&&((Total<=1)||(HHnum>=2)||(HHnum==0))&&(Total<=1||(Total==2&&ts.coil[1].m_nThick>0.45&&mini>0.65)||(Total==3&&ts.coil[1].m_nThick>0.65&&ts.coil[2].m_nThick>0.45&&mini>0.65)))
				{
					return true;
				}
			}
		}
		if((atoi(this->coil[0].m_strCurve)==4||this->coil[0].m_strCurve=="64"))
		{
			int outm=atoi(this->coil[0].m_strOutmark.Mid(2,1));
			if(!flag23&&((atoi(Coil.m_strCurve)==5||Coil.m_strCurve=="65")&&flagc==false&&Coil.m_nThick<1.1&&(outm<1)&&this->coil[0].m_nThick>=0.9)&&((Total<=1)||(HHnum>=2)||(HHnum==0))&&(Total<=1||(Total==2&&ts.coil[1].m_nThick>0.45&&mini>0.65)||(Total==3&&ts.coil[1].m_nThick>0.65&&ts.coil[2].m_nThick>0.45&&mini>0.65)))
				return true;
			if(this->coil[0].m_strOutmark=="DQ0240D1")
			{
				if(((atoi(Coil.m_strCurve)==4||Coil.m_strCurve=="64")&&Coil.m_nThick>2.0&&Coil.m_strOutmark=="AP0740D5")&&((Total<=1)||(HHnum>=2)||(HHnum==0))&&(Total<=1||(Total==2&&ts.coil[1].m_nThick>0.45&&mini>0.65)||(Total==3&&ts.coil[1].m_nThick>0.65&&ts.coil[2].m_nThick>0.45&&mini>0.65)))
					return true;
			}
			if(this->coil[0].m_nThick>2.0&&this->coil[0].m_strOutmark=="AP0740D5")
			{
				if((Coil.m_strOutmark=="DQ0240D1"&&(atoi(Coil.m_strCurve)==4||Coil.m_strCurve=="64"))&&((Total<=1)||(HHnum>=2)||(HHnum==0))&&(Total<=1||(Total==2&&ts.coil[1].m_nThick>0.45&&mini>0.65)||(Total==3&&ts.coil[1].m_nThick>0.65&&ts.coil[2].m_nThick>0.45&&mini>0.65)))
					return true;
			}
		}
		if((atoi(this->coil[0].m_strCurve)==1||atoi(this->coil[0].m_strCurve)==2)&&this->coil[0].m_nThick>0.65&&this->coil[0].m_nThick<1.06&&atoi(this->coil[0].m_strOutmark.Mid(1,1))>=0&&atoi(this->coil[0].m_strOutmark.Mid(1,1))<=9&&((this->coil[0].m_nThick>0.696&&this->coil[0].m_nThick<0.707)||(this->coil[0].m_nThick>0.796&&this->coil[0].m_nThick<0.808)||(this->coil[0].m_nThick>0.896&&this->coil[0].m_nThick<0.909)||(this->coil[0].m_nThick>0.996&&this->coil[0].m_nThick<1.01)))
		{
			bool isdi=false;
			for(int i=0;i<XN;i++)
			{
				if(this->coil[i].m_nOuter!=0)
				{
					if(coil[i].m_strCurve=="13")
					{
						isdi=true;
						break;
					}
				}
			}
			if(isdi==true)
			{
				if((Coil.m_strCurve=="13"&&atoi(Coil.m_strOutmark.Mid(2,1))<2&&Coil.m_nThick<1.1)&&((Total<=1)||(HHnum>=2)||(HHnum==0))&&(Total<=1||(Total==2&&ts.coil[1].m_nThick>0.45&&mini>0.65)||(Total==3&&ts.coil[1].m_nThick>0.65&&ts.coil[2].m_nThick>0.45&&mini>0.65)))
					return true;
			}
			else if(isdi==false)
			{
				if(this->SumWidth()>2760)
				{
					if(((Coil.m_strCurve=="11"||Coil.m_strCurve=="12"||Coil.m_strCurve=="13")&&atoi(Coil.m_strOutmark.Mid(2,1))<2&&Coil.m_nThick<1.1)&&((Total<=1)||(HHnum>=2)||(HHnum==0))&&(Total<=1||(Total==2&&ts.coil[1].m_nThick>0.45&&mini>0.65)||(Total==3&&ts.coil[1].m_nThick>0.65&&ts.coil[2].m_nThick>0.45&&mini>0.65)))
						return true;
				}
				else
				{
					if(((Coil.m_strCurve=="11"||Coil.m_strCurve=="12")&&atoi(Coil.m_strOutmark.Mid(2,1))<2&&Coil.m_nThick<1.1)&&((Total<=1)||(HHnum>=2)||(HHnum==0))&&(Total<=1||(Total==2&&ts.coil[1].m_nThick>0.45&&mini>0.65)||(Total==3&&ts.coil[1].m_nThick>0.65&&ts.coil[2].m_nThick>0.45&&mini>0.65)))
						return true;
				}
			}
		}
		if((this->coil[0].m_strCurve=="11"||this->coil[0].m_strCurve=="12"||this->coil[0].m_strCurve=="13")&&atoi(this->coil[0].m_strOutmark.Mid(2,1))<2&&this->coil[0].m_nThick<1.1)
		{
			if(((atoi(Coil.m_strCurve)==1||atoi(Coil.m_strCurve)==2)&&atoi(Coil.m_strOrderNum.Mid(1,1))>=0&&atoi(Coil.m_strOrderNum.Mid(1,1))<=9&&Coil.m_nThick>0.65&&Coil.m_nThick<1.06)&&((Total<=1)||(HHnum>=2)||(HHnum==0))&&(Total<=1||(Total==2&&ts.coil[1].m_nThick>0.45&&mini>0.65)||(Total==3&&ts.coil[1].m_nThick>0.65&&ts.coil[2].m_nThick>0.45&&mini>0.65))&&((Coil.m_nThick>0.696&&Coil.m_nThick<0.707)||(Coil.m_nThick>0.796&&Coil.m_nThick<0.808)||(Coil.m_nThick>0.896&&Coil.m_nThick<0.909)||(Coil.m_nThick>0.996&&Coil.m_nThick<1.01)))
				return true;
		}
		return false;
	}
//	return false;*/
        int center=0;
	float maxweight=this->coil[0].m_nWeight;
	for(int i=0;i<XN;i++)
	{
		if(this->coil[i].m_nOuter!=0)
		{
			if(this->coil[i].m_nWeight>maxweight)
			{
				center=i;
				maxweight=this->coil[i].m_nWeight;
			}
		}
	}
	bool flag=true;
			if(this->coil[center].MixMatch(Coil))
				flag=flag&&true;
			else
			{
				if(this->coil[center].CurveMatch(Coil)&&this->coil[center].ThickMatch(Coil))
					flag=flag&&true;
				else
					return false;
			}
	return true;
}


BOOL CStack::Testgrade(COb P)
{
	bool flags=false;
	bool flagc=false;
	int s=CheckOutMark(this->coil[0].m_strOutmark,this->coil[0]);
	int c=CheckOutMark(P.m_strOutmark,P);
// 	for(int i=0;i<5;i++)
// 	{
// 		if(this->coil[0].m_strOutmark==mark[i])
// 		{
// 			flags=true;
// 			break;
// 		}
// 	}
	if(s!=37)
		flags=true;
// 	for(i=0;i<5;i++)
// 	{
// 		if(P.m_strOutmark==mark[i])
// 		{
// 			flagc=true;
// 			break;
// 		}
// 	}
	if(c!=37)
		flagc=true;
	if(flags==true)
	{
		if(flagc==true&&s==c)
			return true;
		else if(P.m_strDegree=="1")
			return true;
		else
			return false;
	}
	else
	{
		if(flagc==true)
			return false;
		else
			return true;
	}
}

void CStack::RemoveAll()
{
	for(int i=0;i<XN;i++)
	{
		coil[i].PRI=0;
		coil[i].m_nStoveNum=0;
		coil[i].m_nWidth=0;
		coil[i].m_nThick=0;
		coil[i].m_nOuter=0;
		coil[i].m_nWeight=0;
		coil[i].m_strCurve="";
		coil[i].m_strTrademark="";
		coil[i].m_strCoilNum="";
		coil[i].m_strDate="";
		coil[i].m_strOutmark="";
		coil[i].m_strDegree="";
		coil[i].m_strOrderNum="";
		coil[i].m_nStuffGroup="";
		coil[i].m_nSupplNum="";
		coil[i].UrgenSign=FALSE;
		coil[i].ThickSign=FALSE;
		coil[i].AdoptSign=FALSE;
	}
	Coil_Num=0;
}

int CStack::CheckOutMark(CString Outmark,COb pob)
{
	if(Outmark=="IP1240D1")
		int a=0;
	int num=37;
	for(int i=0;i<5;i++)
	{
		if(mark[i].GetLength()==8&&mark[i]==Outmark)
		{
			num=i;
		}
		else if(mark[i].GetLength()>8)
		{
			int index=0;
			CString str;
			while(index+8<=mark[i].GetLength())
			{
				str=mark[i].Mid(index,8);
				if(Outmark==str)
					num=i;
				index+=8;
			}
		}
	}
	if(Outmark.Mid(0,4)=="DT01"&&pob.m_nThick>1.5)
		num=2;
	return num;
}
