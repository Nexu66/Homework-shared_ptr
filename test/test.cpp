#include"MySharedPtr.hpp"
#include"gtest/gtest.h"
#include"gmock/gmock.h"


class TestMySharedPtr : public testing::Test{
    protected:
struct DestructorTest{
    static bool was_called;
    ~DestructorTest(){ was_called = true; }
    static void ResetIndicator(){was_called = false;}
};
    void SetUp() override {
        DestructorTest::was_called = false;
    }
};
bool TestMySharedPtr::DestructorTest::was_called = false;

TEST_F(TestMySharedPtr, DefaultConstructor){
    using namespace testing;
    MySharedPtr<int> ptr{};

    EXPECT_THAT(ptr.get(), IsNull());
    EXPECT_EQ(ptr.use_count(), 0);
}
TEST_F(TestMySharedPtr, ParametrizedConstructor){
    using namespace testing;
    MySharedPtr<int> ptr{new int{10}};

    EXPECT_THAT(ptr.get(), Pointee(10));
    EXPECT_EQ(ptr.use_count(), 1);
}

TEST_F(TestMySharedPtr, CopyConstructorIncrementsCount){
    using namespace testing;
    MySharedPtr<int> ptr1{new int{10}};
    MySharedPtr<int> ptr2{ptr1};

    EXPECT_THAT(ptr2.get(), Pointee(10));
    EXPECT_EQ(ptr2.use_count(), 2);
    EXPECT_EQ(ptr1.use_count(), 2);
}

TEST_F(TestMySharedPtr, MoveConstructorTransfersOwnership){
    using namespace testing;
    MySharedPtr<int> ptr1{new int{10}};
    MySharedPtr<int> ptr2{std::move(ptr1)};

    EXPECT_THAT(ptr2.get(), Pointee(10));
    EXPECT_THAT(ptr1.get(), IsNull());
    EXPECT_EQ(ptr2.use_count(), 1);
    EXPECT_EQ(ptr1.use_count(), 0);
}

TEST_F(TestMySharedPtr, CopyAssigmentIncrementsCount){
    using namespace testing;
    MySharedPtr<int> ptr1{new int{10}};
    MySharedPtr<int> ptr2;

    ptr2 = ptr1;

    EXPECT_THAT(ptr2.get(), Pointee(10));
    EXPECT_EQ(ptr2.use_count(), 2);
    EXPECT_EQ(ptr1.use_count(), 2);
}


TEST_F(TestMySharedPtr, CopyAssigmentReleasesOwnership){
    using namespace testing;

    MySharedPtr<DestructorTest> ptr1{new DestructorTest};
    MySharedPtr<DestructorTest> ptr2;

    ptr1 = ptr2;

    EXPECT_TRUE(DestructorTest::was_called);
    EXPECT_THAT(ptr1.get(), IsNull());
    EXPECT_EQ(ptr2.use_count(), 0);
    EXPECT_EQ(ptr1.use_count(), 0);

    DestructorTest::ResetIndicator();

    MySharedPtr<DestructorTest> ptr3{new DestructorTest};

    ptr1 = ptr3;

    EXPECT_FALSE(DestructorTest::was_called);
    EXPECT_EQ(ptr1.use_count(), 2);
    EXPECT_EQ(ptr3.use_count(), 2);
}

TEST_F(TestMySharedPtr, SelfCopyAssigment){
    using namespace testing;
    MySharedPtr<int> ptr{new int{10}};
    ptr = ptr;
    EXPECT_THAT(ptr.get(), Pointee(10));
}

TEST_F(TestMySharedPtr, MoveAssigmentTransfersOwnership){
    using namespace testing;

    MySharedPtr<int> ptr1{new int{10}};
    MySharedPtr<int> ptr2{};

    ptr2 = std::move(ptr1);

    EXPECT_THAT(ptr2.get(), Pointee(10));
    EXPECT_THAT(ptr1.get(), IsNull());
    EXPECT_EQ(ptr1.use_count(), 0);
    EXPECT_EQ(ptr2.use_count(), 1);
}

TEST_F(TestMySharedPtr, MoveAssigmentReleasesOwnership){
    using namespace testing;

    MySharedPtr<DestructorTest> ptr1{new DestructorTest};
    MySharedPtr<DestructorTest> ptr2;

    ptr1 = std::move(ptr2);

    EXPECT_TRUE(DestructorTest::was_called);
    EXPECT_THAT(ptr1.get(), IsNull());
    EXPECT_EQ(ptr2.use_count(), 0);
    EXPECT_EQ(ptr1.use_count(), 0);

    DestructorTest::ResetIndicator();

    MySharedPtr<DestructorTest> ptr3{new DestructorTest};

    ptr1 = std::move(ptr3);

    EXPECT_FALSE(DestructorTest::was_called);
    EXPECT_EQ(ptr1.use_count(), 1);
    EXPECT_EQ(ptr3.use_count(), 0);
    EXPECT_THAT(ptr3.get(), IsNull());
}

TEST_F(TestMySharedPtr, SelfMoveAssigment){
    using namespace testing;
    MySharedPtr<int> ptr{new int{10}};
    ptr = std::move(ptr);
    EXPECT_THAT(ptr.get(), Pointee(10));
}

TEST_F(TestMySharedPtr, DestructorReleasesOwnership){
    using namespace testing;
    {
        MySharedPtr<DestructorTest> ptr1{new DestructorTest};
        {
            MySharedPtr<DestructorTest> ptr2{ptr1};
            EXPECT_THAT(ptr2.use_count(), 2);
        }
        EXPECT_THAT(ptr1.use_count(), 1);
        EXPECT_FALSE(DestructorTest::was_called);
    }
    EXPECT_TRUE(DestructorTest::was_called);
}

struct TestAccess{
    int field = 10;
    int Method(){return 20;}
};
TEST_F(TestMySharedPtr, ArrowOperatorGivesAccessToData){
    using namespace testing;
    MySharedPtr<TestAccess> ptr{new TestAccess};
    EXPECT_EQ(ptr->field,10);
    EXPECT_EQ(ptr->Method(),20);
}

TEST_F(TestMySharedPtr, StarOperatorGivesAccessToData){
    using namespace testing;
    MySharedPtr<TestAccess> ptr{new TestAccess};
    EXPECT_EQ((*ptr).field,10);
    EXPECT_EQ((*ptr).Method(),20);
    *ptr = TestAccess{50};
    EXPECT_EQ((*ptr).field,50);
}

TEST_F(TestMySharedPtr, MethodGet){
    using namespace testing;
    MySharedPtr<int> ptr;
    EXPECT_THAT(ptr.get(),IsNull());
    ptr = MySharedPtr<int>{new int{10}};
    EXPECT_THAT(ptr.get(),NotNull());
}

TEST_F(TestMySharedPtr, MethodUseCount){
    using namespace testing;
    MySharedPtr<int> ptr;
    EXPECT_EQ(ptr.use_count(), 0);

    ptr = MySharedPtr<int>{new int{10}};
    EXPECT_EQ(ptr.use_count(), 1);
    {
        MySharedPtr<int> ptr1{ptr};
        EXPECT_EQ(ptr1.use_count(), 2);
    }
    EXPECT_EQ(ptr.use_count(), 1);
}