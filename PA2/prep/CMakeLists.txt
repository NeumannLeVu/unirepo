cmake_minimum_required(VERSION 3.23)

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -g -pedantic -Wall -Wextra -Wno-long-long ")
#set (CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -fno-omit-frame-pointer -fsanitize=address")
#set (CMAKE_LINKER_FLAGS_DEBUG "${CMAKE_LINKER_FLAGS_DEBUG} -fno-omit-frame-pointer -fsanitize=address")

set(CMAKE_CXX_STANDARD 17)

project(examprep)
add_executable(examprep main.cpp)

project(hashtable)
add_executable(hashatable ./hashtable.cpp)

project(bfs)
add_executable(bfs ./bfs.cpp)

project(bfs_mhd_transfers)
add_executable(bfs_mhd_transfers ./bfs_mhd_transfers.cpp)

project(bfs_remaked)
add_executable(bfs_remaked ./bfs_remaked.cpp)

project(bst_set)
add_executable(bst_set ./bst_set.cpp)

project(prep1_letiste)
add_executable(prep1_letiste ./prep1_letiste.cpp)

project(prep2_mhd1)
add_executable(prep2_mhd1 ./prep2_mhd1.cpp)

project(prep3_hash)
add_executable(prep3_hash ./prep3_hash.cpp)

project(prep4_bfs_hash)
add_executable(prep4_bfs_hash ./prep4_bfs_hash.cpp)

project(prep5_bst)
add_executable(prep5_bst ./prep5_bst.cpp)

project(prep6_pkg)
add_executable(prep6_pkg ./prep6_pkg.cpp)

project(prep7_rm_bst)
add_executable(prep7_rm_bst ./prep7_rm_bst.cpp)

project(prep8_shortest_bfs)
add_executable(prep8_shortest_bfs ./prep8_shortest_bfs.cpp)

project(prep9_bst_iter_cpc_operator)
add_executable(prep9_bst_iter_cpc_operator ./prep9_bst_iter_cpc_operator.cpp)

project(bst_iterator)
add_executable(bst_iterator ./bst_iterator.cpp)

project(test7)
add_executable(test7 ./test7.cpp)

project(test8)
add_executable(test8 ./test8.cpp)

project(prep10_bfs_army)
add_executable(prep10_bfs_army ./prep10_bfs_army.cpp)
