#include "rclcpp/rclcpp.hpp"
#include "example_interfaces/msg/string.hpp"
#include "example_interfaces/msg/int16.hpp"
#include "example_interfaces/srv/set_bool.hpp"                        
using namespace std::placeholders;
class NumberCounterNode:public rclcpp::Node{
    public:
    NumberCounterNode() : Node("number_counter"){
        server_=this->create_service<example_interfaces::srv::SetBool>
            ("reset",std::bind(&NumberCounterNode::callbackbool,this,_1,_2));
        subscriber_=this->create_subscription<example_interfaces::msg::Int16>(
            "number",10,std::bind(&NumberCounterNode::publishquan,this,_1));
        publisher_=this->create_publisher<example_interfaces::msg::Int16>("number_count",10);
        RCLCPP_INFO(this->get_logger(),"Counter started");
    }
    private:
    void publishquan(const example_interfaces::msg::Int16::SharedPtr msg){
        auto msg2=example_interfaces::msg::Int16();
        if(msg->data==past){
            count=count+2;
            past=msg->data;
            msg2.data=count;
            publisher_->publish(msg2);
        }
        else{
            past=msg->data;

        }
    }
    void callbackbool(const example_interfaces::srv::SetBool::Request::SharedPtr request,
                    const example_interfaces::srv::SetBool::Response::SharedPtr response){
        if (request->data){
            count=0;
            response->success=true;
            response->message="omg";

        }
    }
    rclcpp::Subscription<example_interfaces::msg::Int16>::SharedPtr subscriber_;
    rclcpp::Publisher<example_interfaces::msg::Int16>::SharedPtr publisher_;
    rclcpp::Service<example_interfaces::srv::SetBool>::SharedPtr server_;
    std::int16_t count;
    std::int16_t past;
};
int main(int argc,char **argv){
    rclcpp::init(argc,argv);
    auto node=std::make_shared<NumberCounterNode>();
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}