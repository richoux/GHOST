#include <ghost/model.hpp>
#include <gtest/gtest.h>
#include <gmock/gmock.h>

namespace ghost
{
	class ModelTest : public ::testing::Test
	{
	public:
		std::vector<int> domain0{0,1,2,3,4,5,6,7,8,9,10};
		std::vector<int> domain1{6,3,12,7,9,4};

		ghost::Variable var0{ 0, &domain0 };
		ghost::Variable var1{ 0, &domain1 };

		std::vector<ghost::Variable> vecvar0{ var0 };
		std::vector<ghost::Variable> vecvar1{ var1 };

		std::vector<std::vector<int>> vecdom0{ domain0 };
		std::vector<std::vector<int>> vecdom1{ domain1 };

		std::map<int, int> map0{ {0,0} };
		std::map<int, int> map1{ {0,0} };
		
		ghost::Model model0{ std::move( vecvar0 ),
		                     std::move( vecdom0 ),
		                     std::move( map0 ),
		                     std::vector<std::shared_ptr<ghost::Constraint>>{},
		                     nullptr,
		                     nullptr,
		                     false };

		ghost::Model model1{ std::move( vecvar1 ),
		                     std::move( vecdom1 ),
		                     std::move( map1 ),
		                     std::vector<std::shared_ptr<ghost::Constraint>>{},
		                     nullptr,
		                     nullptr,
		                     false };
	};

	TEST_F(ModelTest, GetPartialDomain)
	{
		std::vector<int> test0{0,1,2,3,4,5,6,7,8,9,10};
		std::vector<int> test1{3,4,5,6,7,8,9};
		std::vector<int> test2{6,7,8,9,10,0,1};
		std::vector<int> test3{9,10,0,1,2,3,4};

		model0.variables[0].set_value( 0 );
		EXPECT_EQ( model0.get_partial_domain_of_variable(0, 100), test0 );
		EXPECT_EQ( model0.get_partial_domain_of_variable(0, 11), test0 );
		
		model0.variables[0].set_value( 6 );
		EXPECT_EQ( model0.get_partial_domain_of_variable(0, 7), test1 );

		model0.variables[0].set_value( 9 );
		EXPECT_EQ( model0.get_partial_domain_of_variable(0, 7), test2 );

		model0.variables[0].set_value( 1 );
		EXPECT_EQ( model0.get_partial_domain_of_variable(0, 7), test3 );
	}

	TEST_F(ModelTest, GetFullDomain)
	{
		EXPECT_EQ( model0.get_full_domain_of_variable(0), domain0 );
		EXPECT_EQ( model1.get_full_domain_of_variable(0), domain1 );
	}
	
	TEST_F(ModelTest, GetDomainSize)
	{
		EXPECT_EQ( model0.get_domain_size_of_variable( 0 ), 11 );
		EXPECT_EQ( model1.get_domain_size_of_variable( 0 ), 6 );
	}

	TEST_F(ModelTest, GetDomainMin)
	{
		EXPECT_EQ( model0.get_domain_min_value_of_variable( 0 ), 0 );
		EXPECT_EQ( model1.get_domain_min_value_of_variable( 0 ), 3 );
	}

	TEST_F(ModelTest, GetDomainMax)
	{
		EXPECT_EQ( model0.get_domain_max_value_of_variable( 0 ), 10 );
		EXPECT_EQ( model1.get_domain_max_value_of_variable( 0 ), 12 );
	}
}

int main(int argc, char **argv)
{
	::testing::InitGoogleTest(&argc, argv);
	return RUN_ALL_TESTS();
}
