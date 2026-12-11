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

#include <cmath>
#include <algorithm>
#include <numeric>
#include <iostream>

#include "global_constraints/all_equal.hpp"

using ghost::global_constraints::AllEqual;

AllEqual::AllEqual( const std::vector<int>& variables_index )
	: Constraint( variables_index )
{ }

AllEqual::AllEqual( const std::vector<Variable>& variables )
	: Constraint( variables )
{ }

double AllEqual::required_error( const std::vector<Variable*>& variables ) const
{
	_count.clear();
	
	for( auto v : variables )
		if( !_count.contains( v->get_value() ) )
			_count[ v->get_value() ] = 1;
		else
			++_count[ v->get_value() ];

	_max_count_element = *( std::max_element( _count.begin(), _count.end(), [](const auto& c1, const auto& c2){ return c1.second < c2.second; } ) );

	return static_cast<double>( variables.size() - _max_count_element.second );
}

double AllEqual::optional_delta_error( const std::vector<Variable*>& variables, int variable_index, int candidate_value ) const
{
	_delta = 0.0;
	_max_count_element = *( std::max_element( _count.begin(), _count.end(), [](const auto& c1, const auto& c2){ return c1.second < c2.second; } ) );
	
	if( _max_count_element.first == candidate_value )
		--_delta;

	if( _max_count_element.first == variables[ variable_index ]->get_value() )
		++_delta;	
	
	return _delta;	
}

void AllEqual::conditional_update_data_structures( const std::vector<Variable*>& variables, int variable_index, int new_value )
{
	_count[ variables[ variable_index ]->get_value() ] = _count[ variables[ variable_index ]->get_value() ] - 1;

	if( _count.count( new_value ) == 0 )
		_count[ new_value ] = 1;
	else
		_count[ new_value ] = _count[ new_value ] + 1;	
}
