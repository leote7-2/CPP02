/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Fixed.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joaoleote <joaoleote@student.42.fr>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/06 17:11:19 by joaoleote         #+#    #+#             */
/*   Updated: 2025/11/21 12:21:30 by joaoleote        ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/Fixed.hpp"

const int	Fixed:: fractionalBits = 8;

Fixed::Fixed() : value(0) {
	std::cout << "Default constructor called" << std::endl;
}

Fixed::Fixed(const int number) {
	value = number << fractionalBits;
	std::cout << "Int constructor called" << std::endl;
}

Fixed::Fixed(const float number) {
	value = roundf(number * (1 << fractionalBits));
	std::cout << "Float constructor called" << std::endl;
}

Fixed::Fixed(const Fixed &other) {
	std::cout << "Copy constructor called" << std::endl;
	*this = other;
}

Fixed &Fixed::operator = (const Fixed &other) {
	std::cout << "Copy assignment operator called" << std::endl;
	setRawBits(other.getRawBits());
	return (*this);
}

Fixed::~Fixed() {
	std::cout << "Destructor called" << std::endl;
}

int	Fixed::getRawBits(void) const {
	return (value);
}

void	Fixed::setRawBits(int const raw) {
	value = raw;
}

float	Fixed::toFloat(void) const {
	return (static_cast<float>(value) / (1 << fractionalBits));
}

int	Fixed::toInt(void) const {
	return (value >> fractionalBits);
}

bool Fixed::operator>(const Fixed &other) const {
	return (value > other.value);
}

bool Fixed::operator<(const Fixed &other) const {
	return (value < other.value);
}

bool Fixed::operator>=(const Fixed &other) const {
	return (value >= other.value);

}

bool Fixed::operator<=(const Fixed &other) const {
	return (value <= other.value);

}

bool Fixed::operator==(const Fixed &other) const {
	return (value == other.value);

}

bool Fixed::operator!=(const Fixed &other) const {
	return (value != other.value);

}

Fixed Fixed::operator+(const Fixed &other) const {
	return(Fixed(toFloat() + other.toFloat()));
}

Fixed Fixed::operator-(const Fixed &other) const {
	return(Fixed(toFloat() - other.toFloat()));
}

Fixed Fixed::operator*(const Fixed &other) const {
	return(Fixed(toFloat() * other.toFloat()));
}

Fixed Fixed::operator/(const Fixed &other) const {
	return(Fixed(this->toFloat() / other.toFloat()));
}

Fixed Fixed::operator++(void) {
	value++;
	return (*this);
}

Fixed Fixed::operator++(int) {
	Fixed tmp(*this);
	++(*this);
	return (tmp);
}

Fixed Fixed::operator--(void) {
	value--;
	return (*this);
}

Fixed Fixed::operator--(int) {
	Fixed tmp(*this);
	--(*this);
	return (tmp);
}

Fixed	&Fixed::max(Fixed &a, Fixed &b) {
	if (a > b)
		return (a);
	return (b);
}

Fixed	&Fixed::min(Fixed &a, Fixed &b) {
	if (a < b)
		return (a);
	return (b);
}

const Fixed	&Fixed::max(const Fixed &a, const Fixed &b) {
	if (a > b)
		return (a);
	return (b);
}

const Fixed	&Fixed::min(const Fixed &a, const Fixed &b) {
	if (a < b)
		return (a);
	return (b);
}

std::ostream &operator<<(std::ostream &os, Fixed const &fixed) {
	os << fixed.toFloat();
	return (os);
}
