
//获取一条完整的请求消息对象时要进行的业务处理
//REQ_RPC类型对应的回调函数
//但是这里的对应的消息是统一的父类来接收，而父类是无法调用子类的接口的，要么必须在内部获取指定对象
//但是这样会增加用户的使用负担
// void RpcRequest(tewrpc::BaseConnection::ptr con, tewrpc::RpcRequest::ptr &msg)
// {
//     std::cout<<"服务器收到Rpc请求："<<msg->GetMethod()<<std::endl;
//     //获取消息的类型，id
//     auto mtype=msg->Mtype();
//     auto id=msg->Id();
//     //获取正文，并打印
//     std::string body=msg->Serialization();
//     std::cout<<body<<std::endl;
//     //然后再构建一个响应发送回去
//     auto base_rsp=tewrpc::MessageFactory::create<tewrpc::RpcResponse>();
//     base_rsp->SetRcode(tewrpc::RCODE::RCODE_OK);
//     base_rsp->SetId(id);
//     base_rsp->SetType(tewrpc::MTYPE::RSP_RPC);
//     base_rsp->SetResult("33");
//     con->Send(base_rsp);
// }
// //REQ_TOPIC类型对应的回调函数
// void TopicRequest(tewrpc::BaseConnection::ptr con, tewrpc::TopicRequest::ptr &msg)
// {
//     std::cout<<"服务器收到Topic请求："<<msg->GetTopicKey()<<std::endl;
//     //获取消息的类型，id
//     auto mtype=msg->Mtype();
//     auto id=msg->Id();
//     //获取正文，并打印
//     std::string body=msg->Serialization();
//     std::cout<<body<<std::endl;
    
//     //然后再构建一个响应发送回去
//     auto base_rsp=tewrpc::MessageFactory::create<tewrpc::TopicResponse>();
//     base_rsp->SetRcode(tewrpc::RCODE::RCODE_OK);
//     base_rsp->SetId(id);
//     base_rsp->SetType(tewrpc::MTYPE::RSP_RPC);
//     con->Send(base_rsp);
// }
// int main()
// {   
//     auto dispatcher=std::make_shared<tewrpc::Dispatcher>();
//     //首先将对应类型的处理回调函数注册进dispatcher中
//     dispatcher->Register<tewrpc::RpcRequest>(tewrpc::MTYPE::REQ_RPC,RpcRequest);
//     dispatcher->Register<tewrpc::TopicRequest>(tewrpc::MTYPE::REQ_TOPIC,TopicRequest);
//     //设置muduoserver中的回调函数，设置为dispatcher中的onmessage来根据类型决定执行哪个回调函数
//     auto server=tewrpc::ServerFactory::Create(9090);
//     server->SetOnMessageCallback(std::bind(&tewrpc::Dispatcher::Onmessage,dispatcher.get(),std::placeholders::_1,std::placeholders::_2));
//     server->start();
// }

#include "../common/net.hpp"
#include "../common/dispatcher.hpp"
#include "../server/rpc_router.hpp"
static std::unordered_map<std::string,std::string> dict={
    {"hello","你好"},
    {"apple","苹果"},
    {"happy","开心"},
    {"option","选择"}
};
void Add(const Json::Value&rsp,Json::Value&res)
{
    int num1=rsp["num1"].asInt();
    int num2=rsp["num2"].asInt();
    res=num1+num2;
}
void Transalte(const Json::Value&rsp,Json::Value&res)
{
    std::string str=rsp["str"].asString();
    res=dict[str];
}
int main()
{   //服务端，首先先RpcRouter模块注册rpc服务，注册时，是以服务描述对象为单位注册的
    auto rpc_router=std::make_shared<tewrpc::server::RpcRouter>();
    //构建rpc服务描述对象
    auto desc_factor=std::make_shared<tewrpc::server::SDescribleFactory>();
    desc_factor->SetMethodName("Add");
    desc_factor->SetParamDescrible("num1",tewrpc::server::VTYPE::INTEGRAL);
    desc_factor->SetParamDescrible("num2",tewrpc::server::VTYPE::INTEGRAL);
    desc_factor->SetReturnType(tewrpc::server::VTYPE::INTEGRAL);
    desc_factor->SetCallback(Add);
    auto ser_desc=desc_factor->build();
    //向router中注册rpc服务
    rpc_router->Register(ser_desc);
    
    //提供另一种服务，一个服务结点可以提供多种服务
    auto desc_factor2=std::make_shared<tewrpc::server::SDescribleFactory>();
    desc_factor2->SetMethodName("Transalte");
    desc_factor2->SetParamDescrible("str",tewrpc::server::VTYPE::STRING);
    desc_factor2->SetReturnType(tewrpc::server::VTYPE::STRING);
    desc_factor2->SetCallback(Transalte);
    auto ser_desc2=desc_factor2->build();
    rpc_router->Register(ser_desc2);
    



    //将router中的回调函数注册给dispatcher模块
    auto rpc_cb=std::bind(&tewrpc::server::RpcRouter::OnRpcRequest,rpc_router.get(),std::placeholders::_1,std::placeholders::_2);
    auto dispatcher=std::make_shared<tewrpc::Dispatcher>();
    dispatcher->Register<tewrpc::RpcRequest>(tewrpc::MTYPE::REQ_RPC,rpc_cb);

    //将dispatcher中的回调函数,设置muduoserver，dispatcher中的onmessage来根据类型决定执行哪个回调函数
    auto server=tewrpc::ServerFactory::Create(9090);
    server->SetOnMessageCallback(std::bind(&tewrpc::Dispatcher::Onmessage,dispatcher.get(),std::placeholders::_1,std::placeholders::_2));
    server->start();
}