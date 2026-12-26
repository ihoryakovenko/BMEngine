#include <ShortTypes.h>

// #define SHARED_MATH_IMPLEMENTATION
// #define MATH_ENABLE_ERROR_CHECK

#ifdef MATH_ENABLE_ERROR_CHECK
#define MATH_CHECK_ERRORS 1
#else
#define MATH_CHECK_ERRORS 0
#endif

static const f32 Math_Pi = 3.1415927410125732;
static const f32 Math_HalfPi = 1.5707963267948966f;
static const f32 Math_Eps = 1e-4f;

struct Math_Vec3
{
	f32 x;
	f32 y;
	f32 z;

	f32& operator[](u8 Index);
	const f32& operator[](u8 Index) const;
	Math_Vec3 operator/(f32 Scalar) const;
	Math_Vec3 operator-(Math_Vec3 b) const;
	Math_Vec3 operator-() const;
	bool operator==(Math_Vec3 b) const;
	bool operator!=(Math_Vec3 b) const;
};

struct Math_Vec4
{
	f32 x;
	f32 y;
	f32 z;
	f32 w;

	f32& operator[](u8 Index);
	const f32& operator[](u8 Index) const;
	Math_Vec4 operator/(f32 Scalar) const;
	Math_Vec4 operator-(Math_Vec4 b) const;
	Math_Vec4 operator-() const;
	bool operator==(Math_Vec4 b) const;
	bool operator!=(Math_Vec4 b) const;
};

struct Math_Mat4
{
	Math_Vec4 m[4];

	Math_Vec4& operator[](u8 Index);
	const Math_Vec4& operator[](u8 Index) const;
};

bool Math_f32Equal(f32 a, f32 b);
f32 Math_Radians(f32 Deg);

/* VEC FUNCTIONS */

f32 Math_VecDot(Math_Vec3 a, Math_Vec3 b);
Math_Vec3 Math_VecCross(Math_Vec3 a, Math_Vec3 b);
bool Math_IsVecParallel(Math_Vec3 A, Math_Vec3 B);
f32 Math_VecLength(Math_Vec3 v);
bool Math_VecIsNormalized(Math_Vec3 v);
Math_Vec3 Math_VecNormalize(Math_Vec3 v);
Math_Vec3 Math_Vec3RightRH(Math_Vec3 Front, Math_Vec3 Up);

f32 Math_VecDot(Math_Vec4 a, Math_Vec4 b);
bool Math_IsVecParallel(Math_Vec4 A, Math_Vec4 B);
f32 Math_VecLength(Math_Vec4 v);
bool Math_VecIsNormalized(Math_Vec4 v);
Math_Vec4 Math_VecNormalize(Math_Vec4 v);

/* MAT FUNCTIONS */
Math_Mat4 Math_MatIdentity();
Math_Mat4 Math_MatRotate(const Math_Mat4* Matrix, f32 Radians, Math_Vec3 Axis);
Math_Mat4 Math_MatFromEulerZYX(f32 RollX, f32 PitchY, f32 YawZ);
Math_Mat4 Math_MatLookTo(Math_Vec3 Position, Math_Vec3 Forward, Math_Vec3 Up, Math_Vec3 Right);
Math_Mat4 Math_MatOrthoRHZO(f32 Left, f32 Right, f32 Bottom, f32 Top, f32 Near, f32 Far);
Math_Mat4 Math_MatPerspectiveRHZO(f32 FovYRad, f32 Aspect, f32 zNear, f32 zFar);
Math_Mat4 Math_MatTranslate(const Math_Mat4* Matrix, Math_Vec3 Pos);

#ifdef SHARED_MATH_IMPLEMENTATION

bool Math_f32Equal(f32 a, f32 b)
{
	return fabs(a - b) < Math_Eps;
}

f32 Math_Radians(f32 Deg)
{
	return Deg * (Math_Pi / 180.0f);
}

/* VEC FUNCTIONS */
f32& Math_Vec3::operator[](u8 Index)
{
	if (MATH_CHECK_ERRORS && Index > 2)
	{
		assert(false || "Index > 2");
		Index = 0;
	}
	return (&x)[Index];
}

const f32& Math_Vec3::operator[](u8 Index) const
{
	if (MATH_CHECK_ERRORS && Index > 2)
	{
		assert(false || "Index > 2");
		Index = 0;
	}
	return (&x)[Index];
}

Math_Vec3 Math_Vec3::operator/(f32 Scalar) const
{
	return Math_Vec3{ x / Scalar, y / Scalar, z / Scalar };
}

Math_Vec3 Math_Vec3::operator-(Math_Vec3 b) const
{
	return Math_Vec3{ x - b.x, y - b.y, z - b.z };
}

Math_Vec3 Math_Vec3::operator-() const
{
	return Math_Vec3{ -x, -y, -z };
}

bool Math_Vec3::operator==(Math_Vec3 b) const
{
	return Math_f32Equal(x, b.x) && Math_f32Equal(y, b.y) && Math_f32Equal(z, b.z);
}

bool Math_Vec3::operator!=(Math_Vec3 b) const
{
	return !(*this == b);
}

f32 Math_VecDot(Math_Vec3 a, Math_Vec3 b)
{
	return a.x * b.x + a.y * b.y + a.z * b.z;
}

Math_Vec3 Math_VecCross(Math_Vec3 a, Math_Vec3 b)
{
	return { a.y * b.z - a.z * b.y,
			 a.z * b.x - a.x * b.z,
			 a.x * b.y - a.y * b.x };
}

bool Math_IsVecParallel(Math_Vec3 A, Math_Vec3 B)
{
	return fabsf(Math_VecDot(A, B)) >= 1.0f - Math_Eps;
}

f32 Math_VecLength(Math_Vec3 v)
{
	f32 Dot = Math_VecDot(v, v);
	return sqrtf(Dot);
}

bool Math_VecIsNormalized(Math_Vec3 v)
{
	f32 Dot = Math_VecDot(v, v);

	if (MATH_CHECK_ERRORS && isfinite(Dot))
	{
		assert(false || "Dot is infinite");
		return false;
	}

	return fabs(Dot - 1.0f) <= Math_Eps;
}

Math_Vec3 Math_VecNormalize(Math_Vec3 v)
{
	f32 Length = Math_VecLength(v);
	return v / Length;
}

Math_Vec3 Math_Vec3RightRH(Math_Vec3 Front, Math_Vec3 Up)
{
	return Math_VecCross(Front, Up);
}

Math_Vec4 Math_Vec4::operator/(f32 Scalar) const
{
	return Math_Vec4{ x / Scalar, y / Scalar, z / Scalar, w / Scalar };
}

Math_Vec4 Math_Vec4::operator-(Math_Vec4 b) const
{
	return Math_Vec4{ x - b.x, y - b.y, z - b.z, w - b.w };
}

Math_Vec4 Math_Vec4::operator-() const
{
	return Math_Vec4{ -x, -y, -z, -w };
}

bool Math_Vec4::operator==(Math_Vec4 b) const
{
	return Math_f32Equal(x, b.x) &&
		Math_f32Equal(y, b.y) &&
		Math_f32Equal(z, b.z) &&
		Math_f32Equal(w, b.w);
}

bool Math_Vec4::operator!=(Math_Vec4 b) const
{
	return !(*this == b);
}

f32& Math_Vec4::operator[](u8 Index)
{
	if (MATH_CHECK_ERRORS && Index > 3)
	{
		assert(false || "Index > 3");
		Index = 0;
	}
	return (&x)[Index];
}

const f32& Math_Vec4::operator[](u8 Index) const
{
	if (MATH_CHECK_ERRORS && Index > 3)
	{
		assert(false || "Index > 3");
		Index = 0;
	}
	return (&x)[Index];
}

f32 Math_VecDot(Math_Vec4 a, Math_Vec4 b)
{
	return a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w;
}

bool Math_IsVecParallel(Math_Vec4 A, Math_Vec4 B)
{
	return fabsf(Math_VecDot(A, B)) >= 1.0f - Math_Eps;
}

f32 Math_VecLength(Math_Vec4 v)
{
	f32 Dot = Math_VecDot(v, v);
	return sqrtf(Dot);
}

bool Math_VecIsNormalized(Math_Vec4 v)
{
	f32 Dot = Math_VecDot(v, v);

	if (MATH_CHECK_ERRORS && !isfinite(Dot))
	{
		assert(false || "Dot is infinite");
		return false;
	}

	return fabsf(Dot - 1.0f) <= Math_Eps;
}

Math_Vec4 Math_VecNormalize(Math_Vec4 v)
{
	f32 Length = Math_VecLength(v);
	return v / Length;
}

/* MAT FUNCTIONS */
Math_Vec4& Math_Mat4::operator[](u8 Index)
{
	if (MATH_CHECK_ERRORS && Index > 3)
	{
		assert(false || "Index > 3");
		Index = 0;
	}

	return m[Index];
}

const Math_Vec4& Math_Mat4::operator[](u8 Index) const
{
	if (MATH_CHECK_ERRORS && Index > 3)
	{
		assert(false || "Index > 3");
		Index = 0;
	}

	return m[Index];
}

Math_Mat4 Math_MatIdentity()
{
	return Math_Mat4{	1.0, 0.0, 0.0, 0.0,
						0.0, 1.0, 0.0, 0.0,
						0.0, 0.0, 1.0, 0.0,
						0.0, 0.0, 0.0, 1.0, };
}

Math_Mat4 Math_MatRotate(const Math_Mat4* Matrix, f32 Radians, Math_Vec3 Axis)
{
	if (MATH_CHECK_ERRORS)
	{
		if (!Matrix)
		{
			assert(false || "Matrix is nullptr");
			return Math_MatIdentity();
		}

		if (!Math_VecIsNormalized(Axis))
		{
			assert(false || "Axis is not normalized");
			Axis = Math_VecNormalize(Axis);
		}
	}

	const f32 c = cosf(Radians);
	const f32 s = sinf(Radians);
	const f32 t = 1.0f - c;

	const f32 x = Axis.x;
	const f32 y = Axis.y;
	const f32 z = Axis.z;

	Math_Mat4 Rotation = { 0 };

	Rotation[0][0] = t * x * x + c;
	Rotation[0][1] = t * x * y + s * z;
	Rotation[0][2] = t * x * z - s * y;

	Rotation[1][0] = t * x * y - s * z;
	Rotation[1][1] = t * y * y + c;
	Rotation[1][2] = t * y * z + s * x;

	Rotation[2][0] = t * x * z + s * y;
	Rotation[2][1] = t * y * z - s * x;
	Rotation[2][2] = t * z * z + c;

	Rotation[3][3] = 1.0f;

	// Result = Matrix * Rotation
	Math_Mat4 Result = { 0 };
	for (int Col = 0; Col < 4; ++Col)
	{
		for (int Row = 0; Row < 4; ++Row)
		{
			Result[Col][Row] =
				(*Matrix)[0][Row] * Rotation[Col][0] +
				(*Matrix)[1][Row] * Rotation[Col][1] +
				(*Matrix)[2][Row] * Rotation[Col][2] +
				(*Matrix)[3][Row] * Rotation[Col][3];
		}
	}

	return Result;
}

Math_Mat4 Math_MatFromEulerZYX(f32 RollX, f32 PitchY, f32 YawZ)
{
	const f32 cx = cosf(RollX), sx = sinf(RollX);
	const f32 cy = cosf(PitchY), sy = sinf(PitchY);
	const f32 cz = cosf(YawZ), sz = sinf(YawZ);

	Math_Mat4 Result = { 0 };

	Result[0][0] = cz * cy;
	Result[0][1] = sz * cy;
	Result[0][2] = -sy;

	Result[1][0] = cz * sy * sx - sz * cx;
	Result[1][1] = sz * sy * sx + cz * cx;
	Result[1][2] = cy * sx;

	Result[2][0] = cz * sy * cx + sz * sx;
	Result[2][1] = sz * sy * cx - cz * sx;
	Result[2][2] = cy * cx;

	Result[3][3] = 1.0f;
	return Result;
}

Math_Mat4 Math_MatLookTo(Math_Vec3 Position, Math_Vec3 Forward, Math_Vec3 Up, Math_Vec3 Right)
{
	if (MATH_CHECK_ERRORS)
	{
		if (!Math_VecDot(Up, Up))
		{
			assert(false || "Up is zero vector");
		}

		if (!Math_VecDot(Forward, Forward))
		{
			assert(false || "Forward is zero vector");
		}

		if (!Math_VecIsNormalized(Up))
		{
			assert(false || "Up is not normalized");
			Up = Math_VecNormalize(Up);
		}

		if (!Math_VecIsNormalized(Forward))
		{
			assert(false || "Forward is not normalized");
			Forward = Math_VecNormalize(Forward);
		}
	}

	Math_Mat4 Result = { 0 };

	Result[0][0] = Right.x;
	Result[0][1] = Up.x;
	Result[0][2] = -Forward.x;

	Result[1][0] = Right.y;
	Result[1][1] = Up.y;
	Result[1][2] = -Forward.y;

	Result[2][0] = Right.z;
	Result[2][1] = Up.z;
	Result[2][2] = -Forward.z;

	Result[3][0] = -Math_VecDot(Right, Position);
	Result[3][1] = -Math_VecDot(Up, Position);
	Result[3][2] = Math_VecDot(Forward, Position);
	Result[3][3] = 1.0f;

	return Result;
}

Math_Mat4 Math_MatOrthoRHZO(f32 Left, f32 Right, f32 Bottom, f32 Top, f32 Near, f32 Far)
{
	if (MATH_CHECK_ERRORS)
	{
		assert((Right > Left) && "Right must be greater than Left");
		assert((Top > Bottom) && "Top must be greater than Bottom");
		assert((Far > Near) && "Far must be greater than Near");
	}

	Math_Mat4 Result = { 0 };

	Result[0][0] = 2.0f / (Right - Left);
	Result[1][1] = 2.0f / (Top - Bottom);
	Result[2][2] = -1.0f / (Far - Near);

	Result[3][0] = -(Right + Left) / (Right - Left);
	Result[3][1] = -(Top + Bottom) / (Top - Bottom);
	Result[3][2] = -Near / (Far - Near);
	Result[3][3] = 1.0f;

	return Result;
}

Math_Mat4 Math_MatPerspectiveRHZO(f32 FovYRad, f32 Aspect, f32 zNear, f32 zFar)
{
	if (MATH_CHECK_ERRORS)
	{
		assert((FovYRad > 0.0f && FovYRad < Math_Pi) && "FovYRad must be in (0, PI)");
		assert((Aspect > 0.0f) && "Aspect must be positive");
		assert((zNear > 0.0f) && "zNear must be positive");
		assert((zFar > zNear) && "zFar must be greater than zNear");
	}

	const f32 S = 1.0f / tanf(FovYRad * 0.5f);

	Math_Mat4 Result = { 0 };

	Result[0][0] = S / Aspect;
	Result[1][1] = S;
	Result[2][2] = zFar / (zNear - zFar);
	Result[2][3] = -1.0f;
	Result[3][2] = (zFar * zNear) / (zNear - zFar);

	return Result;
}

Math_Mat4 Math_MatTranslate(const Math_Mat4* Matrix, Math_Vec3 Pos)
{
	if (MATH_CHECK_ERRORS)
	{
		assert(Matrix && "Matrix is null");
		return Math_MatIdentity();
	}

	Math_Mat4 Result = *Matrix;

	for (u32 Row = 0; Row < 4; ++Row)
	{
		Result[3][Row] =
			(*Matrix)[0][Row] * Pos.x +
			(*Matrix)[1][Row] * Pos.y +
			(*Matrix)[2][Row] * Pos.z +
			(*Matrix)[3][Row];
	}

	return Result;
}

#endif // SHARED_MATH_IMPLEMENTATION
