#include <bits/stdc++.h>
#include <sstream>
#include <string>

using namespace std;

void BinarytoHex(string binnum,ofstream &out)
{
    char hexa[1000];
    string app="";
    int temp;
    long int i=0,j=0;

    while(binnum[i]){
        binnum[i] = binnum[i] -48;
        ++i;
    }
    --i;
    while(i-2>=0){
        temp =  binnum[i-3] *8 + binnum[i-2] *4 +  binnum[i-1] *2 + binnum[i] ;
        if(temp > 9)
            hexa[j++] = temp + 55;
        else
            hexa[j++] = temp + 48;
        i=i-4;
    }
    if(i ==1)
        hexa[j] = binnum[i-1] *2 + binnum[i] + 48 ;
    else if(i==0)
        hexa[j] =  binnum[i] + 48 ;
    else
        --j;

    while(j>=0){
        app += hexa[j--];
    }
    out<<app<<endl;
}


string  decimalToBinary_two(int n)
{
    std::string binary = std::bitset<2>(n).to_string(); 

    return binary;
}


string  decimalToBinary_six(int n)
{

    std::string binary = std::bitset<6>(n).to_string(); 


    return binary;

}


int main()
{
    string binary,bin;
    ifstream input;
    input.open("input.txt");
    ofstream output;
    output.open("output_binary.txt");
    ofstream output2;
    output2.open("output_hexa.txt");

    string op, rs, rt, rd, j,cons ;
    string instruction,fil;

    string opn,rdn, rsn, rtn ;

    output2<<"v2.0 raw"<<endl;

    string R[2][10];
    int temp=1;

    R[0][0] = "Add";
    R[1][0] = "0000";


    R[0][1] = "Sub";
    R[1][1] = "0001";


    R[0][2] = "And";
    R[1][2] = "0010";


    R[0][3] = "Or";
    R[1][3] = "0011";


    R[0][4] = "Addi";
    R[1][4] = "0100";


    R[0][5] = "lw";
    R[1][5] = "0101";


    R[0][6] = "sw";
    R[1][6] = "0110";


    R[0][7] = "Beq";
    R[1][7] = "0111";

    R[0][8] = "Bgt";
    R[1][8] = "1000";


    R[0][9] = "Jump";
    R[1][9] = "1001";

    string registers[2][4];

    registers[0][0] = "$t0"; 
    registers[1][0] = "00";

    registers[0][1] = "$t1";
    registers[1][1] = "01";

    registers[0][2] = "$s0";
    registers[1][2] = "10";

    registers[0][3] = "$v0";
    registers[1][3] = "11";


    int i;
    while(input>>instruction)
    {

        for( i=0; i<10; i++)
        {
            if(instruction == R[0][i])
            {

                op = R[1][i];

                break;
            }

        }
        if(i==10)
        {
            cout<<"Instruction not found!"<<endl;

        }
        if(op=="0000"||op=="0001"||op=="0010"||op=="0011")     // Add + Sub + And + Or
        {
            string rs,rd,rt;
            input>>rd>>rs>>rt;
            int count = 0;
            for(int i=0; i<4; i++)
            {
                if(count==3)
                {
                    break;
                }
                
                if(rs==registers[0][i])
                {
                    rsn = registers[1][i];
                    count++;
                }
                if(rt==registers[0][i])
                {
                    rtn = registers[1][i];
                    count++;
                }
                if(rd==registers[0][i])
                {
                    rdn = registers[1][i];
                    count++;
                }
            }

            if(temp)
            {
                output<<op<<rdn<<rsn<<rtn<<endl;
                binary=op+rdn+rsn+rtn;
                BinarytoHex(binary,output2);

                output<< binary <<endl;

            }
            else
            {
                output<<endl;
            }

            temp=1;
        }
        else if(op=="0100")      //addi
        {
            string shstr;
            stringstream shstrtemp;
            int imm;
            string immBin;
            input>>rd>>rs>>imm;
            if( imm>2)
            {
                cout<<"Invalid Address"<<endl;
                temp=0;
            }
            if( imm<-1)
            {

                cout<<"Invalid Address"<<endl;
                temp=0;
            }
            else
            {
                immBin=decimalToBinary_two(imm);
            }
            int count = 0;
            for(int i=0; i<4; i++)
            {
                if(count==3)
                {
                    break;
                }
                if(rd==registers[0][i])
                {
                    rdn = registers[1][i];
                    if(rdn=="00" && op=="0100")
                    {
                        cout<<"Zero can't be used"<<endl;
                        temp=0;
                        break;
                    }
                    count++;
                }

                if(rs==registers[0][i])
                {
                    rsn = registers[1][i];
                    if(rsn=="00" && (op=="0101"))
                    {
                        cout<<"Zero can't be used"<<endl;
                        temp=0;
                        break;
                    }
                    count++;
                }
            }

            j ="000";

            if(temp)
            {

                output<<op<<rdn<<rsn<<immBin<<endl;
                binary=op+rdn+rsn+immBin;

                BinarytoHex(binary,output2);
            }
            else
            {
                output<<endl;
            }

            temp=1;
        }


        else if(op=="0101"||op=="0110")       //lw+sw
        {
            string rdin, rsin;
            string immediate, source;
            input>>rdin>>source;
            for(int i=0; i<source.length(); i++)
            {
                if(source[i]=='$')
                {
                    rsin = rsin+source[i]+source[i+1]+source[i+2];
                    break;
                }
            }
            for(int i=0; i<source.length(); i++)
            {
                if(source[i]=='(')
                    break;
                immediate = immediate+source[i];
            }
            int value = atoi(immediate.c_str());
            int count = 0;
            for(int i=0; i<4; i++)
            {
                if(count==3)
                {
                    break;
                }
                if(rdin==registers[0][i])
                {
                    rdn = registers[1][i];
                    count++;
                }
                if(rsin==registers[0][i])
                {
                    rsn = registers[1][i];
                    count++;
                }

            }

            if(value >=-1 && value <=2)
            {
                string shbin=decimalToBinary_two(value);

                immediate = shbin;

                if(temp)
                {
                    output<<op<<rdn<<rsn<<immediate<<endl;
                    binary=op+rdn+rsn+immediate;
                    BinarytoHex(binary,output2);
                }
                else
                {
                    output<<endl;
                }

            }
            else
            {
                cout<<"Invalid Offset!"<<endl;
                output<<endl;
            }
            temp=1;


        }

        else if(op=="0111"||op=="1000")     // Beq + Bgt
        {
            int imm;
            string immBin;
            input>>rd>>rs>>imm;
            if( imm<-1)
            {
                cout<<"Invalid Address   <0"<<endl;
                temp=0;
            }
            if(imm>2)
            {
                cout<<"Invalid Address     >4"<<endl;
                temp=0;
            }

            else
            {
                immBin=decimalToBinary_two(imm);

            }

            int count = 0;
            for(int i=0; i<4; i++)
            {
                if(count==2)
                {
                    break;
                }
                if(rd==registers[0][i])
                {
                    rdn = registers[1][i];
                    count++;
                }

                if(rs==registers[0][i])
                {
                    rsn = registers[1][i];
                    count++;
                }
            }

            j ="000";

            if(temp)
            {

                output<<op<<rdn<<rsn<<immBin<<endl;
                binary=op+rdn+rsn+immBin;

                BinarytoHex(binary,output2);
            }
            else
            {
                output<<endl;
            }

            temp=1;
        }


        else if(op=="1001")       //Jump
        {
            string shstr;
            stringstream shstrtemp;
            int imm,temp=1;;
            string immBin;


            input>>imm;
            if(imm<-1) 
            {
                cout<<"Invalid address"<<endl;
                temp=0;

            }
            if(imm>2)  
            {
                cout<<"Invalid address"<<endl;
                temp=0;

            }
            else
            {
                immBin=decimalToBinary_six(imm);
            }
           

            if(temp)
            {
                rs="00";
                rt="00";

                output<<op<<immBin<< endl;
                binary=op + immBin;
                BinarytoHex(binary,output2);
            }
            else
            {
                output<<endl;
            }

            temp=1;
        }
    }

    cout<<"Successfully converted to binary as well as hexadecimal"<<endl;

    return 0;
}
