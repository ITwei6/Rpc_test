
#include <iostream>
// #include <random>
// #include <string>
// #include <sstream>
// #include <iomanip>
// #include <atomic>
// //uuid 由8位一字节的数字以及一个8字节的序列化构成，不过都需要以16进制形式展示
// void Uuid()
// {   
//     std::stringstream ss;
//     //1.首先构造一个机器随机数生成对象
//     std::random_device rd;
//     //2.再以机器随机数为种子构建伪随机数对象
//     std::mt19937 generator (rd());
//     //3.再构建限定随机数范围对象
//     std::uniform_int_distribution<int> distribution(0,255);
//     //4.生成8个1字节的随机数，每个随机数转换为16进制
//     for (int i=0; i<8; i++)
//     {
//         if(i==4||i==6)ss<<"-";
//         ss<<std::setw(2)<<std::setfill('0')<<std::hex<<distribution(generator); 
//         //每一个随机数都要转换为16进制，并且有2个间距，不足的用0补位 如果随机数是1 则转换位16进制位01
//     }
//     //5.再生成一个8字节的序列号，用静态变量，每次函数结束都不会修改变化
//     static std::atomic<size_t> seq(0);
//     size_t st=seq.fetch_add(1);//每次序号都递增
//     //将该8字节的序号，每一个字节转换为16进制
//     //00 00 00 00 00 00 00 01
//     ss<<"-";
//     for(int i=7;i>0;i--)
//     {
//         if(i==5)ss<<"-";
//         ss<<std::setw(2)<<std::setfill('0')<<std::hex<<((st>>(i*8))&0xFF);//获取一个字节的数 
//         //每一个随机数都要转换为16进制，并且有2个间距，不足的用0补位 如果随机数是1 则转换位16进制位01
//     }
//     std::cout<<ss.str()<<std::endl;
    
// }
// int main()
// {
//     Uuid();
// }
#include "message.hpp"


int main()
{
    //1.针对rpc请求消息的测试
    //构建一个rpc消息对象
    // tewrpc::RpcRequest::ptr rrp=tewrpc::MessageFactory::create<tewrpc::RpcRequest>();
    // rrp->SetMethod("add");
    // Json::Value params;
    // params["num1"]=11;
    // params["num2"]=22;
    // rrp->SetParams(params);
    // std::string str=rrp->Serialization();
    // std::cout<<str<<std::endl;

    // //服务器端重新构建一个rpc消息对象,用来接收发送过来的消息
    // tewrpc::RpcRequest::ptr rrp2=tewrpc::MessageFactory::create<tewrpc::RpcRequest>();
    // rrp2->Deserialization(str);
    // bool ret=rrp2->Check();
    // if(ret==false)return -1;
    // std::cout<<rrp2->GetMethod()<<std::endl;
    // std::cout<<rrp2->GetParams()["num1"]<<std::endl;
    // std::cout<<rrp2->GetParams()["num2"]<<std::endl;

    //2.针对topic请求消息的测试
    //客户端构建一个topic消息对象
    // tewrpc::TopicRequest::ptr trp=tewrpc::MessageFactory::create<tewrpc::TopicRequest>();
    // trp->SetTopicKey("music");
    // trp->SetOptype(tewrpc::TOPIC_OPTYPE::TOPIC_PUBISH);
    // trp->SetMsg("我真的好想你");
    // std::string str=trp->Serialization();
    // std::cout<<str<<std::endl;

    // //服务器端重新构建一个topic消息对象,用来接收发送过来的消息
    // tewrpc::TopicRequest::ptr trp2=tewrpc::MessageFactory::create<tewrpc::TopicRequest>();
    // bool ret=trp2->Deserialization(str);
    // if(ret==false)return -1;
    // ret=trp2->Check();
    // if(ret==false)return -1;
    // std::cout<<trp2->GetTopicKey()<<std::endl;
    // std::cout<<(int)trp2->GetOptype()<<std::endl;
    // std::cout<<trp2->GetMsg()<<std::endl;

    
    //3.针对service请求消息的测试
    //客户端构建一个service消息对象
    // tewrpc::ServiceRequest::ptr srp=tewrpc::MessageFactory::create<tewrpc::ServiceRequest>();
    // srp->SetMethod("add");
    // srp->SetOptype(tewrpc::SERVICE_OPTYPE::SERVICE_REGISTER);
    // Json::Value host;
    // host[KEY_SERVICE_IP]="127.0.0.1";
    // host[KEY_SERVICE_PORT]=8080;
    // srp->SetHost(host);
    // std::string str=srp->Serialization();
    // std::cout<<str<<std::endl;
    // //服务器端重新构建一个service消息对象,用来接收发送过来的消息
    // tewrpc::ServiceRequest::ptr srp2=tewrpc::MessageFactory::create<tewrpc::ServiceRequest>();
    // bool ret=srp2->Deserialization(str);
    // if(ret==false)return -1;
    // ret=srp2->Check();
    // if(ret==false)return -1;
    // std::cout<<srp2->GetMethod()<<std::endl;
    // std::cout<<(int)srp2->GetOptype()<<std::endl;
    // std::cout<<srp2->GetHost()[KEY_SERVICE_IP]<<std::endl;
    // std::cout<<srp2->GetHost()[KEY_SERVICE_PORT]<<std::endl;  
    
    // //4.针对rpc响应消息进行测试
    // tewrpc::RpcResponse::ptr rrp=tewrpc::MessageFactory::create<tewrpc::RpcResponse>();
    // rrp->SetRcode(tewrpc::RCODE::RCODE_OK);
    // rrp->SetResult(33);
    // std::string str=rrp->Serialization();
    // std::cout<<str<<std::endl;
    // std::cout<<"-----------------------------------\n";
    // tewrpc::RpcResponse::ptr rrp2=tewrpc::MessageFactory::create<tewrpc::RpcResponse>();
    // rrp2->Deserialization(str);
    // bool ret=rrp2->Check();
    //     if(ret==false)return -1;
    // std::cout<<(int)rrp2->GetRcode()<<std::endl;
    // std::cout<<rrp2->GetResult()<<std::endl;
    
    // //5.针对topic响应消息进行测试
    // tewrpc::TopicResponse::ptr trp=tewrpc::MessageFactory::create<tewrpc::TopicResponse>();
    // trp->SetRcode(tewrpc::RCODE::RCODE_OK);
    // std::string str=trp->Serialization();
    // std::cout<<str<<std::endl;
    // std::cout<<"-----------------------------------\n";
    // tewrpc::TopicResponse::ptr trp2=tewrpc::MessageFactory::create<tewrpc::TopicResponse>();
    // trp2->Deserialization(str);
    // bool ret=trp2->Check();
    //     if(ret==false)return -1;
    // std::cout<<(int)trp2->GetRcode()<<std::endl;

    //6.针对service响应消息进行测试
    tewrpc::ServiceResponse::ptr srp=tewrpc::MessageFactory::create<tewrpc::ServiceResponse>();
    srp->SetRcode(tewrpc::RCODE::RCODE_OK);
    srp->SetOptype( tewrpc::SERVICE_OPTYPE::SERVICE_DISCOVERY);
    srp->SetMethod("add");
    std::vector<Json::Value> addrs;
    Json::Value val1,val2;
    val1[KEY_SERVICE_IP]="127.0.0.1";
    val1[KEY_SERVICE_PORT]=8080;
    val2[KEY_SERVICE_IP]="127.0.0.2";
    val2[KEY_SERVICE_PORT]=8085;
    addrs.push_back(val1);
    addrs.push_back(val2);
    srp->SetHosts(addrs);
    std::string str=srp->Serialization();
    std::cout<<str<<std::endl;
    std::cout<<"-----------------------------------\n";
    tewrpc::ServiceResponse::ptr srp2=tewrpc::MessageFactory::create<tewrpc::ServiceResponse>();
    srp2->Deserialization(str);
    bool ret=srp2->Check();
        if(ret==false)return -1;
    std::cout<<(int)srp2->GetRcode()<<std::endl;
    std::cout<<(int)srp2->GetOptype()<<std::endl;
    std::cout<<srp2->GetMethod()<<std::endl;
    std::vector<Json::Value> addrs1=srp2->GetHosts();
    for(auto&addr:addrs1)
    {
         std::cout<<addr[KEY_SERVICE_IP]<<":"<<addr[KEY_SERVICE_PORT]<<std::endl;
    }
    return 0;
}