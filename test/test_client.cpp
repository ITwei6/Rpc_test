// #include "message.hpp"
// #include "net.hpp"
// #include "dispatcher.hpp"
//
// void RpcResponse(tewrpc::BaseConnection::ptr con, tewrpc::RpcResponse::ptr &msg)
// {
//     std::cout<<"客户端收到Rpc响应：";
//     // 获取消息的类型，id
//     auto mtype = msg->Mtype();
//     auto id = msg->Id();
//     // 获取正文，并打印
//     std::string body = msg->Serialization();
//     std::cout << body << std::endl;
// }
// //针对Topic响应做对应的回调处理
// void TopicResponse(tewrpc::BaseConnection::ptr con, tewrpc::TopicResponse::ptr &msg)
// {
//     std::cout<<"客户端收到Topic响应：";
//     // 获取消息的类型，id
//     auto mtype = msg->Mtype();
//     auto id = msg->Id();
//     // 获取正文，并打印
//     std::string body = msg->Serialization();
//     std::cout << body << std::endl;
// }
// int main()
// {
//     auto dispatcher=std::make_shared<tewrpc::Dispatcher>();
//     //首先将对应类型的处理回调函数注册进dispatcher中
//     dispatcher->Register<tewrpc::RpcResponse>(tewrpc::MTYPE::RSP_RPC,RpcResponse);
//     dispatcher->Register<tewrpc::TopicResponse>(tewrpc::MTYPE::RSP_TOPIC,TopicResponse);
//     //设置muduoserver中的回调函数，设置为dispatcher中的onmessage来根据类型决定执行哪个回调函数
//     auto client = tewrpc::ClientFactory::Create("127.0.0.1", 9090);
//     client->SetOnMessageCallback(std::bind(&tewrpc::Dispatcher::Onmessage,dispatcher.get(),std::placeholders::_1,std::placeholders::_2));
//     client->connect();
//     // 连接成功后就可以发送请求了
//     auto base_req=tewrpc::MessageFactory::create<tewrpc::RpcRequest>();
//     base_req->SetId("111");
//     base_req->SetType(tewrpc::MTYPE::REQ_RPC);
//     base_req->SetMethod("add");
//     Json::Value params;
//     params["num1"]=11;
//     params["num2"]=22;
//     base_req->SetParams(params);
//     //构建好请求就可以发送给服务器了
//     client->send(base_req);
//     sleep(2);
//     auto base_req2=tewrpc::MessageFactory::create<tewrpc::TopicRequest>();
//     base_req2->SetId("222");
//     base_req2->SetType(tewrpc::MTYPE::REQ_TOPIC);
//     base_req2->SetOptype(tewrpc::TOPIC_OPTYPE::TOPIC_CREATE);
//     base_req2->SetTopicKey("new");
//     client->send(base_req2);
//     sleep(10);
//     client->shutdown();
// }

#include "../common/net.hpp"
#include "../common/dispatcher.hpp"
#include "../client/requestor.hpp"
#include "../client/rpc_caller.hpp"
void Callback(const Json::Value&result)
{
    DebugLog("result:%d",result.asInt());
}
int main()
{

    // 首先需要将服务的所有的回调函数全部设置完毕
    auto requestor = std::make_shared<tewrpc::client::Requestor>();
    auto rpc_caller = std::make_shared<tewrpc::client::RpcCaller>(requestor);
    auto dispatcher = std::make_shared<tewrpc::Dispatcher>();
    auto rsp_callback = std::bind(&tewrpc::client::Requestor::OnResponse, requestor.get(), std::placeholders::_1, std::placeholders::_2);
    // 首先将requestor模块的针对响应的接口注册给dispatcher模块
    dispatcher->Register<tewrpc::BaseMessage>(tewrpc::MTYPE::RSP_RPC, rsp_callback);
    // 将dispatcher中的针对消息的接口设置给客户端client中回调函数,dispatcher中的onmessage来根据类型决定执行哪个回调函数
    auto client = tewrpc::ClientFactory::Create("127.0.0.1", 9090);
    client->SetOnMessageCallback(std::bind(&tewrpc::Dispatcher::Onmessage, dispatcher.get(), std::placeholders::_1, std::placeholders::_2));
    client->connect();
    // 连接成功后就可以发送请求了
    auto conn = client->connection();
    // 同步调用
    Json::Value params, result;
    params["str"]="apple";
    bool ret = rpc_caller->call(conn, "Transalte", params, result);
    if (ret != false)
    {
         DebugLog("result:%s",result.asString().c_str());
    }







    // params["num1"] = 11;
    // params["num2"] = 22;
    // // 同步调用会阻塞在这里，当响应到来，接收到响应并根据id来找到请求描述对象，将结果设置进去，就会唤醒get
    // bool ret = rpc_caller->call(conn, "Add", params, result);
    // if (ret != false)
    // {
    //     DebugLog("result:%d",result.asInt());
    // }
    // std::cout<<"------------------------------------"<<std::endl;
    // params["num1"] = 32;
    // params["num2"] = 33;
    // std::future<Json::Value> rsp_future;
    // ret=rpc_caller->call(conn,"Add",params,rsp_future);
    // if(ret!=false)
    // {
    //     //异步请求，不会阻塞，会直接往后执行，但是遇到get如果没有获取到结果就会阻塞住。 
    //     DebugLog("result:%d",rsp_future.get().asInt());
    // }
    // std::cout<<"------------------------------------"<<std::endl;
    // params["num1"] = 1002;
    // params["num2"] = 12;
    // ret=rpc_caller->call(conn,"Add",params,Callback);
    // std::cout<<"------------------------------------"<<std::endl;
    // sleep(5);
    client->shutdown();
}