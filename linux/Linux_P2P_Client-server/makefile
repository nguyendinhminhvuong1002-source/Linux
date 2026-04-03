PROJ_NAME := chat_app

CXX := g++


CXXFLAGS := -Ilib/core -Ilib/command -Ilib/Network

SRCS :=	inc/core/Peernode.cpp \
        inc/core/Peerconnection.cpp \
        inc/core/Nodeinfo.cpp \
        inc/Network/NetworkManager.cpp \
        inc/command/CommandProcessor.cpp

OBJS := $(SRCS:.cpp=.o)


$(PROJ_NAME): $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $(PROJ_NAME)


%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(PROJ_NAME)