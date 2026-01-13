#!/usr/bin/env python3
import rclpy
from rclpy.node import Node
from example_interfaces.msg import String

class RobotNewsStationNode(Node):

    def __init__(self):
        self.robot_name_="C3PO"
        self.started_=0
        super().__init__("robot_news_station")
        self.publisher_=self.create_publisher(String,"robot_news",10)
        self.timer_=self.create_timer(0.5,self.publish_news)
        self.get_logger().info("Robot News Station Started.")

    def publish_news(self):
        msg = String()
        msg.data = "Hello, this is "+self.robot_name_+" From robot station at "+str(self.started_)
        self.publisher_.publish(msg)
        self.started_+=1


def main(args=None):
    rclpy.init(args=args)
    node = RobotNewsStationNode()
    rclpy.spin(node)
    rclpy.shutdown()
if __name__=="__main__":
    main()