# ROS 2 Humble Tutorials

A hands-on workspace built while following the official
[ROS 2 Humble tutorials](https://docs.ros.org/en/humble/Tutorials.html). It
contains the packages and sample bags I created while learning the ROS 2
basics: workspaces and packages, C++/Python publisher–subscriber nodes, an
`rclcpp` component, and `rosbag2` record/playback.

This is a learning workspace, not a reusable library.

## What this demonstrates

- **Workspace & packages** — a `colcon` workspace with `ament_cmake` and
  `ament_python` packages.
- **Publisher / subscriber** — minimal talker and listener nodes in both C++
  (`rclcpp`) and Python (`rclpy`), exchanging `std_msgs/msg/String` on
  `/topic`.
- **Components** — a minimal component-style node (`VincentDriver`) registered
  with `rclcpp_components` and built as a shared library.
- **rosbag2** — recording, inspecting, filtering and replaying `turtlesim`
  topics; two sample bags are included under `bag_files/`.
- **ROS 2 CLI** — exploring nodes, topics and messages with `ros2 node`,
  `ros2 topic` and `ros2 bag` in `turtlesim`.

## Packages

| Package | Build type | Contents |
|---|---|---|
| [`cpp_pubsub`](ros2_ws/src/cpp_pubsub) | `ament_cmake` | `talker` / `listener` C++ nodes; `VincentDriver` component |
| [`py_pubsub`](ros2_ws/src/py_pubsub) | `ament_python` | `talker` / `listener` Python nodes |
| [`my_package`](ros2_ws/src/my_package) | `ament_cmake` | Minimal C++ node from the package-creation tutorial |

## Build

Requires ROS 2 Humble on Ubuntu 22.04.

```bash
source /opt/ros/humble/setup.bash

cd ros2_ws
colcon build --symlink-install
source install/setup.bash
```

## Run

C++ publisher / subscriber:

```bash
# terminal 1
ros2 run cpp_pubsub talker
# terminal 2
ros2 run cpp_pubsub listener
```

Python publisher / subscriber:

```bash
ros2 run py_pubsub talker
ros2 run py_pubsub listener
```

Component node:

```bash
ros2 run cpp_pubsub vincent_driver
```

The talker prints `Publishing: 'Hello, world! N'` and the listener prints
`I heard: 'Hello, world! N'`. The component is a skeleton; it registers and
spins but intentionally contains no behaviour yet.

## rosbag2 sample data

`bag_files/` contains two recordings of `turtlesim` topics:

| Bag | Contents |
|---|---|
| `rosbag2_2026_12_08-16_32_36/` | Raw recording — `/turtle1/cmd_vel`, 32 messages |
| `subset/` | Filtered subset — `/turtle1/pose` and `/turtle1/cmd_vel`, 1466 messages |

Inspect and replay:

```bash
ros2 bag info bag_files/subset

# optional: a turtlesim window to watch the replay
ros2 run turtlesim turtlesim_node

ros2 bag play bag_files/subset
ros2 topic echo /turtle1/pose
```

## Repository layout

```text
.
├── bag_files/              # rosbag2 recordings of turtlesim topics
└── ros2_ws/
    └── src/
        ├── cpp_pubsub/     # rclcpp talker/listener + VincentDriver component
        ├── py_pubsub/      # rclpy talker/listener
        └── my_package/     # ament_cmake package-creation tutorial
```

## Notes

The upstream tutorial repositories `ros2/examples` and `ros/ros_tutorials`
were cloned into `ros2_ws/src/` locally while following the tutorials but are
not vendored here. To reproduce the full tutorial layout:

```bash
cd ros2_ws/src
git clone https://github.com/ros2/examples.git
git clone https://github.com/ros/ros_tutorials.git
```

`colcon` build artifacts (`build/`, `install/`, `log/`) are ignored.

## References

- [ROS 2 Humble tutorials](https://docs.ros.org/en/humble/Tutorials.html)
- [Writing a simple publisher and subscriber (C++)](https://docs.ros.org/en/humble/Tutorials/Beginner-Client-Libraries/Writing-A-Simple-Cpp-Publisher-And-Subscriber.html)
- [Writing a simple publisher and subscriber (Python)](https://docs.ros.org/en/humble/Tutorials/Beginner-Client-Libraries/Writing-A-Simple-Py-Publisher-And-Subscriber.html)
- [Recording and playing back data](https://docs.ros.org/en/humble/Tutorials/Beginner-CLI-Tools/Recording-And-Playing-Back-Data/Recording-And-Playing-Back-Data.html)
