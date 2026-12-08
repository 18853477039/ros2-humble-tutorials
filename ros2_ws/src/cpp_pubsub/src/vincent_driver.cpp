#include <rclcpp/rclcpp.hpp>
#include <rclcpp_components/register_node_macro.hpp>

namespace palomino
{
    class VincentDriver : public rclcpp::Node
    {
	    public:
  // 必须接收 NodeOptions 参数，并转发给基类 Node
  explicit VincentDriver(const rclcpp::NodeOptions & options)
  : Node("vincent_driver", options)
  {
    // 初始化代码...
  }
    };
}

RCLCPP_COMPONENTS_REGISTER_NODE(palomino::VincentDriver)

