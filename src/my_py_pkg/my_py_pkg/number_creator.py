#!/usr/bin/env python3
import rclpy
from rclpy.node import Node
from example_interfaces.msg import Int16

class Numbercreatornode(Node):

    def __init__(self):
        super().__init__("number_creator")
        self.declare_parameter("number",2)
        self.declare_parameter("timer_period",1.0)
        self.number1=self.get_parameter("number").value
        self.timer1=self.get_parameter("timer_period").value
        self.publisher=self.create_publisher(Int16,"/number",10)
        self.timer=self.create_timer(self.timer1,self.publishnum)
        self.get_logger().info("num_creator started")
    def publishnum(self):
        msg=Int16()
        msg.data=self.number1
        self.publisher.publish(msg)

def main(args=None):
    rclpy.init(args=args)
    node = Numbercreatornode()
    rclpy.spin(node)
    rclpy.shutdown()
if __name__=="__main__":
    main()