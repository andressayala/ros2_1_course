#include "rclcpp/rclcpp.hpp"
#include "example_interfaces/msg/int16.hpp"
#include "example_interfaces/msg/string.hpp"
using namespace std::chrono_literals;
class NumberCreatorNode:public rclcpp::Node{
    public:
    NumberCreatorNode() : Node("number_publisher"){
        this->declare_parameter("number",2);
        this->declare_parameter("timer_period",1.0);
        double timer1=this->get_parameter("timer_period").as_double();
        number=this->get_parameter("number").as_int();
        publish_=this->create_publisher<example_interfaces::msg::Int16>("number",10);
        timer_=this->create_wall_timer(std::chrono::duration<double>(timer1),
                                        std::bind(&NumberCreatorNode::numpublish,this));
        RCLCPP_INFO(this->get_logger(),"Number publish started");

    }
    private:
    void numpublish(){
        auto msg=example_interfaces::msg::Int16();
        msg.data=number;
        publish_->publish(msg);
    }
    rclcpp::Publisher<example_interfaces::msg::Int16>::SharedPtr publish_;
    rclcpp::TimerBase::SharedPtr timer_;
    std::int16_t number;
};
int main(int argc,char **argv){
    rclcpp::init(argc,argv);
    auto node=std::make_shared<NumberCreatorNode>();
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}