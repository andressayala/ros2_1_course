#include "rclcpp/rclcpp.hpp"
#include "my_battery_interfaces/msg/led_panel_status.hpp"
#include "my_battery_interfaces/srv/battery_led.hpp"
using namespace std::chrono_literals;
using namespace std::placeholders;
class LedPanelNode:public rclcpp::Node{
    public:
    LedPanelNode() : Node("led_panel"){
        this->declare_parameter("led1",0);
        this->declare_parameter("led2",0);
        this->declare_parameter("led3",0);
        leds[0]=this->get_parameter("led1").as_int();
        leds[1]=this->get_parameter("led2").as_int();
        leds[2]=this->get_parameter("led3").as_int();
        service_=this->create_service<my_battery_interfaces::srv::BatteryLed>
        ("set_led",std::bind(&LedPanelNode::ledcallback,this,_1,_2));

        publisher_=this->create_publisher<my_battery_interfaces::msg::LedPanelStatus>("led_panel_state",10);
    }
    private:
    void ledcallback(const my_battery_interfaces::srv::BatteryLed::Request::SharedPtr request,
                    const my_battery_interfaces::srv::BatteryLed::Response::SharedPtr response)
                    {
        int16_t lednumber=request->lednumber;
        bool ledstatus=request->power;
        auto msg2=my_battery_interfaces::msg::LedPanelStatus();
        switch(lednumber){
            case 1:
            if (ledstatus){leds[0]=1;}else{leds[0]=0;}
            break;
            case 2:
            if (ledstatus){leds[1]=1;}else{leds[1]=0;}
            break;
            case 3:
            if (ledstatus){leds[2]=1;}else{leds[2]=0;}
            break;
            default:
            RCLCPP_WARN(this->get_logger(),"Just recieved aun unknown led position: %d",lednumber);
            break;
        }
        for (int i=0;i<3;i++){
            msg2.lednumber=leds[i];
            if (leds[i]){msg2.status=1;}else{msg2.status=0;}
            publisher_->publish(msg2);
        }
        response->status=true;
    }
    rclcpp::Service<my_battery_interfaces::srv::BatteryLed>::SharedPtr service_;
    rclcpp::Publisher<my_battery_interfaces::msg::LedPanelStatus>::SharedPtr publisher_;
    std::int16_t leds[3]={0,0,0};
};
int main(int argc,char **argv){
    rclcpp::init(argc,argv);
    auto node=std::make_shared<LedPanelNode>();
    rclcpp::spin(node);
    rclcpp::shutdown();
    return 0;
}