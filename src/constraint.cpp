/*
 * GHOST (General meta-Heuristic Optimization Solving Tool) is a C++ framework
 * designed to help developers to model and implement optimization problem
 * solving. It contains a meta-heuristic solver aiming to solve any kind of
 * combinatorial and optimization real-time problems represented by a CSP/COP/EF-CSP/EF-COP. 
 *
 * First developed to solve game-related optimization problems, GHOST can be used for
 * any kind of applications where solving combinatorial and optimization problems. In
 * particular, it had been designed to be able to solve not-too-complex problem instances
 * within some milliseconds, making it very suitable for highly reactive or embedded systems.
 * Please visit https://github.com/richoux/GHOST for further information.
 *
 * Copyright (C) 2014-2026 Florian Richoux
 *
 * This file is part of GHOST.
 * GHOST is free software: you can redistribute it and/or
 * modify it under the terms of the GNU General Public License as published
 * by the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.

 * GHOST is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.

 * You should have received a copy of the GNU General Public License
 * along with GHOST. If not, see http://www.gnu.org/licenses/.
 */

#include <algorithm>
#include <iterator>
#include <limits>

#include "constraint.hpp"

using ghost::Constraint;

Constraint::Constraint( const std::vector<int>& variables_index )
	: _variables_index( variables_index ),
	  _current_error( std::numeric_limits<double>::max() ),
	  _id( 0 ),
	  _is_optional_delta_error_defined( true ),
	  _tmp_double(0.0),
	  _tmp_int1(0),
	  _tmp_int2(0)
{ }

Constraint::Constraint( const std::vector<Variable>& variables )
	: _variables_index( std::vector<int>( variables.size() ) ),
	  _current_error( std::numeric_limits<double>::max() ),
	  _id( 0 ),
	  _is_optional_delta_error_defined( true ),
	  _tmp_double(0.0),
	  _tmp_int1(0),
	  _tmp_int2(0)
{
	std::transform( variables.begin(),
	                variables.end(),
	                _variables_index.begin(),
	                [&](const auto& v){ return v.get_id(); } );
}

double Constraint::error() const
{
	_tmp_double = required_error( _variables );
	if( std::isnan( _tmp_double ) )
		throw nanException( _variables );
	if( _tmp_double < 0 )
		throw negativeException( _variables );
	return _tmp_double;
}

double Constraint::delta_error( int variable1_index, int candidate_value1, int variable2_index, int candidate_value2, bool consider_two_variables ) const
{
	_tmp_int1 = _variables_position.at( variable1_index );
	_tmp_double = optional_delta_error( _variables, _tmp_int1, candidate_value1 );
	if( consider_two_variables )
	{
		_tmp_int2 = _variables_position.at( variable2_index );
		_tmp_double = optional_delta_error( _variables, _tmp_int2, candidate_value2 );
	}
	
	if( std::isnan( _tmp_double ) )
	{
		std::vector<ghost::Variable> changed_variables;
		for( auto& var: _variables )
			changed_variables.emplace_back( *var );

		changed_variables[ _tmp_int1 ].set_value( candidate_value1 );
		if( consider_two_variables )
			changed_variables[ _tmp_int2 ].set_value( candidate_value2 );

		throw nanException( changed_variables );
	}
	return _tmp_double;
}

double Constraint::simulate_delta( int variable1_index, int candidate_value1, int variable2_index, int candidate_value2, bool consider_two_variables );
{
	if( _is_optional_delta_error_defined ) [[likely]]
	{
		return delta_error( variable1_index, candidate_value1, variable2_index, candidate_value2, consider_two_variables );
	}
	else
	{
		_tmp_int1 = _variables[ _variables_position[ variable1_index ] ]->get_value();
		_variables[ _variables_position[ variable1_index ] ]->set_value( candidate_value1 );
		if( consider_two_variables )
		{
			_tmp_int2 = _variables[ _variables_position[ variable2_index ] ]->get_value();
			_variables[ _variables_position[ variable2_index ] ]->set_value( candidate_value2 );
		}
			
		_tmp_double = this->error();
		
		_variables[ _variables_position[ variable1_index ] ]->set_value( _tmp_int1 );
		if( consider_two_variables )
			_variables[ _variables_position[ variable1_index ] ]->set_value( _tmp_int2 );

		return _tmp_double - _current_error;
	}
}

bool Constraint::has_variable( int var_id ) const
{
	return _variables_position.count( var_id ) > 0;
}

double Constraint::optional_delta_error( const std::vector<Variable*>& variables, int var_index, int candidate_value ) const
{
	_is_optional_delta_error_defined = false;
	throw deltaErrorNotDefinedException();
}

void Constraint::conditional_update_data_structures( const std::vector<Variable*>& variables, int index, int new_value ) { }
